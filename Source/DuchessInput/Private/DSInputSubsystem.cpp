
#include "DSInputSubsystem.h"

#include "DSInputConfig.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "UserSettings/EnhancedInputUserSettings.h"


struct FDSInputMappingEntry : TSharedFromThis<FDSInputMappingEntry>
{
	FGameplayTag InputMappingTag;
	TWeakObjectPtr<const UInputMappingContext> InputMappingContext = nullptr;
	int32 Priority = 0;
	bool bRegisterWithSettings = true;
	bool bIsEnabled = false;
};

struct FDSInputActionEntry : TSharedFromThis<FDSInputActionEntry>
{
	FGameplayTag InputActionTag;
	TWeakObjectPtr<const UInputAction> InputAction = nullptr;
};

struct FDSInputBindingEntry : TSharedFromThis<FDSInputBindingEntry>
{
	FGameplayTag InputActionTag;
	TWeakObjectPtr<UEnhancedInputComponent> InputComponent;
	FOnInputBindingDelegate Delegate;
	ETriggerEvent TriggerEvent;
	TMap<TWeakPtr<FDSInputActionEntry>, int32> BindingHandleMap;
};

struct FDSInputConfigEntry : TSharedFromThis<FDSInputConfigEntry>
{
	TArray<FGameplayTag> MappingTags;
	TArray<FDSInputMappingEntryHandle> Mappings;
	TArray<FDSInputActionEntryHandle> Actions;
};


UDSInputSubsystem::UDSInputSubsystem()
{
}

UDSInputSubsystem* UDSInputSubsystem::Get(const UObject* ContextObject)
{
	if (!IsValid(ContextObject))
	{
		return nullptr;
	}

	if (const APlayerController* PC = Cast<APlayerController>(ContextObject))
	{
		return ULocalPlayer::GetSubsystem<UDSInputSubsystem>(PC->GetLocalPlayer());
	}

	if (const APawn* Pawn = Cast<APawn>(ContextObject))
	{
		return Get(Cast<APlayerController>(Pawn->GetController()));
	}

	if (const UActorComponent* AsComp = Cast<UActorComponent>(ContextObject))
	{
		return Get(AsComp->GetOwner());
	}

	if (!ContextObject->IsA<AActor>())
	{
		const UObject* Outer = ContextObject->GetOuter();
		while (Outer)
		{
			if (const AActor* OuterActor = Cast<AActor>(Outer))
			{
				return Get(OuterActor);
			}
			Outer = Outer->GetOuter();
		}
	}

	if (UWorld* World = GEngine->GetWorldFromContextObject(ContextObject, EGetWorldErrorMode::ReturnNull))
	{
		return Get(World->GetFirstPlayerController());
	}

	return nullptr;
}

void UDSInputSubsystem::AddInputConfig(const UDSInputConfig* InputConfig)
{
	if (!IsValid(InputConfig))
	{
		return;
	}

	if (ConfigMap.Contains(InputConfig))
	{
		return;
	}

	TSharedPtr<FDSInputConfigEntry> Entry = MakeShared<FDSInputConfigEntry>();

	for (const FDSInputAction& Action : InputConfig->InputActions)
	{
		Entry->Actions.Add(AddInputAction(Action.InputActionTag, Action.InputAction));
	}

	for (const FGameplayTag& Tag : InputConfig->InputMappingTags)
	{
		AddInputMappingTag(Tag);
		Entry->MappingTags.Add(Tag);
	}

	for (const FDSInputMapping& Mapping : InputConfig->InputMappings)
	{
		Entry->Mappings.Add(AddInputMapping(Mapping.InputMappingTag, Mapping.InputMapping,
		                                    Mapping.bRegisterWithSettings));
	}

	ConfigMap.Add(InputConfig, MoveTemp(Entry));
}

void UDSInputSubsystem::RemoveInputConfig(const UDSInputConfig* InputConfig)
{
	TSharedPtr<FDSInputConfigEntry> Entry = ConfigMap.FindRef(InputConfig);
	if (!Entry.IsValid())
	{
		return;
	}

	for (FDSInputActionEntryHandle Action : Entry->Actions)
	{
		RemoveInputAction(Action);
	}

	for (FDSInputMappingEntryHandle Mapping : Entry->Mappings)
	{
		RemoveInputMapping(Mapping);
	}

	for (const FGameplayTag& Tag : Entry->MappingTags)
	{
		RemoveInputMappingTag(Tag);
	}

	ConfigMap.Remove(InputConfig);
}

void UDSInputSubsystem::AddInputMappingTag(const FGameplayTag& InputMappingTag)
{
	if (!InputMappingTag.IsValid())
	{
		return;
	}

	if (MappingTags.HasTagExact(InputMappingTag))
	{
		return;
	}

	MappingTags.AddTag(InputMappingTag);

	UpdateMappingTags();
}


void UDSInputSubsystem::RemoveInputMappingTag(const FGameplayTag& InputMappingTag)
{
	if (!InputMappingTag.IsValid())
	{
		return;
	}


	if (!MappingTags.HasTagExact(InputMappingTag))
	{
		return;
	}

	MappingTags.RemoveTag(InputMappingTag);

	UpdateMappingTags();
}

FDSInputMappingEntryHandle UDSInputSubsystem::AddInputMapping(const FGameplayTag& InputMappingTag,
                                                              const UInputMappingContext* InputMappingContext,
                                                              int32 Priority, bool bRegisterWithSettings)
{
	if (!InputMappingTag.IsValid() || !IsValid(InputMappingContext))
	{
		return FDSInputMappingEntryHandle();
	}

	TSharedPtr<FDSInputMappingEntry> Entry = MakeShared<FDSInputMappingEntry>();
	Entry->InputMappingTag = InputMappingTag;
	Entry->InputMappingContext = InputMappingContext;
	Entry->Priority = Priority;
	Entry->bRegisterWithSettings = bRegisterWithSettings;

	FInputMappingEntryList& List = MappingMap.FindOrAdd(InputMappingTag);
	List.Add(Entry);

	if (UEnhancedInputLocalPlayerSubsystem* IS = GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		if (bRegisterWithSettings)
		{
			if (UEnhancedInputUserSettings* Settings = IS->GetUserSettings())
			{
				Settings->RegisterInputMappingContext(InputMappingContext);
			}
		}

		if (InputMappingTag.MatchesAny(MappingTags))
		{
			FModifyContextOptions Options = {};
			Options.bIgnoreAllPressedKeysUntilRelease = false;
			IS->AddMappingContext(InputMappingContext, Priority, Options);
			Entry->bIsEnabled = true;
		}
	}

	UpdateMappingTags();

	return FDSInputMappingEntryHandle(Entry);
}

void UDSInputSubsystem::RemoveInputMapping(FDSInputMappingEntryHandle Handle)
{
	if (!Handle.IsValid())
	{
		return;
	}

	TSharedPtr<FDSInputMappingEntry> Entry = Handle.GetEntry();
	FInputMappingEntryList* ListPtr = MappingMap.Find(Entry->InputMappingTag);

	if (!ListPtr || !ListPtr->Contains(Entry))
	{
		return;
	}

	ListPtr->Remove(Entry);

	if (const UInputMappingContext* InputMappingContext = Entry->InputMappingContext.Get())
	{
		if (UEnhancedInputLocalPlayerSubsystem* IS = GetLocalPlayer()->GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>())
		{
			if (Entry->bIsEnabled)
			{
				IS->RemoveMappingContext(InputMappingContext);
			}

			if (Entry->bRegisterWithSettings)
			{
				if (UEnhancedInputUserSettings* Settings = IS->GetUserSettings())
				{
					Settings->UnregisterInputMappingContext(InputMappingContext);
				}
			}
		}
	}
}


FDSInputActionEntryHandle UDSInputSubsystem::AddInputAction(FGameplayTag InputActionTag,
                                                            const UInputAction* InputAction)
{
	if (!InputActionTag.IsValid() || !IsValid(InputAction))
	{
		return FDSInputActionEntryHandle();
	}

	TSharedPtr<FDSInputActionEntry> ActionEntry = MakeShared<FDSInputActionEntry>();
	ActionEntry->InputActionTag = InputActionTag;
	ActionEntry->InputAction = InputAction;

	FInputActionEntryList& List = ActionMap.FindOrAdd(InputActionTag);
	List.Add(ActionEntry);

	for (FGameplayTag Tag = InputActionTag; Tag.IsValid(); Tag = Tag.RequestDirectParent())
	{
		FInputBindingEntryList* BindingListPtr = BindingMap.Find(Tag);

		if (!BindingListPtr)
		{
			continue;
		}

		for (TSharedPtr<FDSInputBindingEntry> BindingEntry : *BindingListPtr)
		{
			check(!BindingEntry->BindingHandleMap.Contains(ActionEntry))

			if (UEnhancedInputComponent* IC = BindingEntry->InputComponent.Get())
			{
				auto Lambda = [this, BindingEntry, InputActionTag](const FInputActionInstance& Instance)
				{
					BindingEntry->Delegate.ExecuteIfBound(CreateInputActionInfo(InputActionTag, Instance));
				};

				int32 BindingHandle = IC->BindActionInstanceLambda(InputAction, BindingEntry->TriggerEvent, Lambda).
				                          GetHandle();
				BindingEntry->BindingHandleMap.Add(ActionEntry, BindingHandle);
			}
		}
	}

	return FDSInputActionEntryHandle(ActionEntry);
}

void UDSInputSubsystem::RemoveInputAction(const FDSInputActionEntryHandle& Handle)
{
	if (!Handle.IsValid())
	{
		return;
	}

	TSharedPtr<FDSInputActionEntry> ActionEntry = Handle.GetEntry();
	FInputActionEntryList* ListPtr = ActionMap.Find(ActionEntry->InputActionTag);

	if (!ListPtr || !ListPtr->Contains(ActionEntry))
	{
		return;
	}

	ListPtr->RemoveSingleSwap(ActionEntry);

	for (FGameplayTag Tag = ActionEntry->InputActionTag; Tag.IsValid(); Tag = Tag.RequestDirectParent())
	{
		FInputBindingEntryList* BindingListPtr = BindingMap.Find(Tag);

		if (!BindingListPtr)
		{
			continue;
		}

		for (TSharedPtr<FDSInputBindingEntry> BindingEntry : *BindingListPtr)
		{
			check(BindingEntry->BindingHandleMap.Contains(ActionEntry))

			if (UEnhancedInputComponent* IC = BindingEntry->InputComponent.Get())
			{
				if (BindingEntry->BindingHandleMap.Contains(ActionEntry))
				{
					int32 BindingHandle = BindingEntry->BindingHandleMap.FindAndRemoveChecked(ActionEntry);
					IC->RemoveBindingByHandle(BindingHandle);
				}
			}
		}
	}
}

FDSInputBindingEntryHandle UDSInputSubsystem::AddInputBinding(FGameplayTag InputActionTag,
                                                              UEnhancedInputComponent* InputComponent,
                                                              FOnInputBindingDynamicDelegate Delegate,
                                                              ETriggerEvent TriggerEvent)
{
	FOnInputBindingDelegate WrapperDelegate;
	if (Delegate.IsBound())
	{
		WrapperDelegate.BindLambda(
			[Delegate](const FDSInputActionInfo& InputActionInfo)
			{
				Delegate.Execute(InputActionInfo);
			});
	}
	return AddInputBinding(InputActionTag, InputComponent, WrapperDelegate, TriggerEvent);
}

FDSInputBindingEntryHandle UDSInputSubsystem::AddInputBinding(const FGameplayTag& InputActionTag,
                                                              UEnhancedInputComponent* InputComponent,
                                                              FOnInputBindingDelegate Delegate,
                                                              ETriggerEvent TriggerEvent)
{
	if (!InputActionTag.IsValid() || !IsValid(InputComponent) || !Delegate.IsBound())
	{
		return FDSInputBindingEntryHandle();
	}

	TSharedPtr<FDSInputBindingEntry> BindingEntry = MakeShared<FDSInputBindingEntry>();
	BindingEntry->InputActionTag = InputActionTag;
	BindingEntry->InputComponent = InputComponent;
	BindingEntry->Delegate = Delegate;
	BindingEntry->TriggerEvent = TriggerEvent;

	FInputBindingEntryList& List = BindingMap.FindOrAdd(InputActionTag);
	List.Add(BindingEntry);

	for (const TTuple<FGameplayTag, FInputActionEntryList>& Tuple : ActionMap)
	{
		const FGameplayTag& Tag = Tuple.Key;
		const FInputActionEntryList& ActionEntries = Tuple.Value;

		if (!Tag.MatchesTag(InputActionTag))
		{
			continue;
		}

		for (TSharedPtr<FDSInputActionEntry> ActionEntry : ActionEntries)
		{
			auto Lambda = [this, BindingEntry, ActionEntry](const FInputActionInstance& Instance)
			{
				BindingEntry->Delegate.ExecuteIfBound(CreateInputActionInfo(ActionEntry->InputActionTag, Instance));
			};

			int32 BindingHandle = InputComponent->BindActionInstanceLambda(
				ActionEntry->InputAction.Get(), BindingEntry->TriggerEvent, Lambda).GetHandle();

			BindingEntry->BindingHandleMap.Add(ActionEntry, BindingHandle);
		}
	}

	return FDSInputBindingEntryHandle(BindingEntry);
}

void UDSInputSubsystem::RemoveInputBinding(const FDSInputBindingEntryHandle& Handle)
{
	if (!Handle.IsValid())
	{
		return;
	}

	TSharedPtr<FDSInputBindingEntry> BindingEntry = Handle.GetEntry();
	FInputBindingEntryList* ListPtr = BindingMap.Find(BindingEntry->InputActionTag);

	if (!ListPtr || !ListPtr->Contains(BindingEntry))
	{
		return;
	}

	ListPtr->RemoveSingleSwap(BindingEntry);

	if (UEnhancedInputComponent* IC = BindingEntry->InputComponent.Get())
	{
		for (TTuple<TWeakPtr<FDSInputActionEntry>, int> Tuple : BindingEntry->BindingHandleMap)
		{
			IC->RemoveBindingByHandle(Tuple.Value);
		}
	}
}

void UDSInputSubsystem::UpdateMappingTags()
{
	UEnhancedInputLocalPlayerSubsystem* IS = GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!IS)
	{
		return;
	}

	for (const TTuple<FGameplayTag, FInputMappingEntryList>& Tuple : MappingMap)
	{
		const FGameplayTag& Tag = Tuple.Key;
		const FInputMappingEntryList& MappingEntries = Tuple.Value;

		if (Tag.MatchesAny(MappingTags))
		{
			for (TSharedPtr<FDSInputMappingEntry> Entry : MappingEntries)
			{
				if (!Entry->bIsEnabled)
				{
					FModifyContextOptions Options = {};
					Options.bIgnoreAllPressedKeysUntilRelease = false;
					IS->AddMappingContext(Entry->InputMappingContext.Get(), Entry->Priority, Options);
					Entry->bIsEnabled = true;
				}
			}
		}
		else
		{
			for (TSharedPtr<FDSInputMappingEntry> Entry : MappingEntries)
			{
				if (Entry->bIsEnabled)
				{
					IS->RemoveMappingContext(Entry->InputMappingContext.Get());
					Entry->bIsEnabled = false;
				}
			}
		}
	}
}

FDSInputActionInfo UDSInputSubsystem::CreateInputActionInfo(const FGameplayTag& InputActionTag,
                                                            FInputActionInstance ActionInstance)
{
	FDSInputActionInfo Result;

	Result.InputTag = InputActionTag;
	Result.TriggerEvent = ActionInstance.GetTriggerEvent();
	Result.Value = ActionInstance.GetValue();
	Result.ElapsedProcessedTime = ActionInstance.GetElapsedTime();
	Result.ElapsedTriggeredTime = ActionInstance.GetTriggeredTime();
	Result.LastTriggeredWorldTime = ActionInstance.GetLastTriggeredWorldTime();
	Result.SourceAction = ActionInstance.GetSourceAction();

	return Result;
}

// UEnhancedInputLocalPlayerSubsystem* UDSInputSubsystem::GetEnhancedInputSubsystem() const
// {
// 	const ULocalPlayer* LP = nullptr;
// 	AActor* Owner = GetOwner();
// 	if (!Owner)
// 	{
// 		return nullptr;
// 	}
//
// 	if (APlayerController* PC = Cast<APlayerController>(Owner))
// 	{
// 		LP = PC->GetLocalPlayer();
// 	}
//
// 	if (APawn* Pawn = Cast<APawn>(Owner))
// 	{
// 		if (APlayerController* PC = Cast<APlayerController>(Pawn->GetController()))
// 		{
// 			LP = PC->GetLocalPlayer();
// 		}
// 	}
//
// 	if (UWorld* World = Owner->GetWorld())
// 	{
// 		if (UGameInstance* GI = World->GetGameInstance())
// 		{
// 			for (ULocalPlayer* LPI : GI->GetLocalPlayers())
// 			{
// 				if (IsValid(LPI))
// 				{
// 					LP = LPI;
// 					break;
// 				}
// 			}
// 		}
// 	}
//
// 	if (LP)
// 	{
// 		return LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
// 	}
//
// 	return nullptr;
// }
//
// UEnhancedInputComponent* UDSInputSubsystem::GetOwnerInputComponent() const
// {
// 	UInputComponent* Result = nullptr;
// 	if (AActor* Owner = GetOwner())
// 	{
// 		if (APlayerController* PC = Cast<APlayerController>(Owner))
// 		{
// 			Result = PC->InputComponent;
// 		}
// 		else if (APawn* Pawn = Cast<APawn>(Owner))
// 		{
// 			Result = Pawn->InputComponent;
// 		}
// 		else if (UInputComponent* InputComp = Owner->FindComponentByClass<UInputComponent>())
// 		{
// 			Result = InputComp;
// 		}
// 	}
//
// 	return Cast<UEnhancedInputComponent>(Result);
// }

// void UDSInputSubsystem::BeginPlay()
// {
// 	Super::BeginPlay();
//
// 	for (TSoftObjectPtr<const UDSInputConfig> InputConfig : DefaultInputConfigs)
// 	{
// 		if (!InputConfig.IsNull())
// 		{
// 			const UDSInputConfig* IC = InputConfig.LoadSynchronous();
// 			AddInputConfig(IC);
// 		}
// 	}
// }
