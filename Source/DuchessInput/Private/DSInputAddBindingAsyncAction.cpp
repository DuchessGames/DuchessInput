#include "DSInputAddBindingAsyncAction.h"

#include "DSInputFunctionLibrary.h"
#include "EnhancedInputComponent.h"

UDSInputAddBindingAsyncAction* UDSInputAddBindingAsyncAction::AddInputBinding(UObject* WorldContextObject, FGameplayTag InputActionTag)
{
	if (!InputActionTag.IsValid())
	{
		FFrame::KismetExecutionMessage(TEXT("InputAddBindingAsyncAction was passed a invalid Input Action Tag"), ELogVerbosity::Error);
		return nullptr;
	}

	UEnhancedInputComponent* InputComponent;
	UDSInputSubsystem* Subsystem;

	UDSInputFunctionLibrary::FindInputComponentAndSubsystem(WorldContextObject, InputComponent, Subsystem);

	if (!IsValid(InputComponent) || !IsValid(Subsystem))
	{
		return nullptr;
	}

	UDSInputAddBindingAsyncAction* Action = NewObject<UDSInputAddBindingAsyncAction>();

	Action->ActionTag = InputActionTag;
	Action->InputComponent = InputComponent;
	Action->Subsystem = Subsystem;

	return Action;
}

void UDSInputAddBindingAsyncAction::Activate()
{
	Super::Activate();

	auto InputBindingLambda = [this](FOnInputBindingDynamicMulticastDelegate Delegate, ETriggerEvent TriggerEvent)
	{
		FOnInputBindingDelegate WrapperDelegate;
		if (Delegate.IsBound())
		{
			WrapperDelegate.BindLambda(
				[Delegate](const FDSInputActionInfo& InputActionInfo)
				{
					Delegate.Broadcast(InputActionInfo);
				});
		}
		return Subsystem->AddInputBinding(ActionTag, InputComponent, WrapperDelegate, TriggerEvent);
	};

	if (OnTriggered.IsBound())
	{
		BindingHandles.Add(InputBindingLambda(OnTriggered, ETriggerEvent::Triggered));
	}

	if (OnStarted.IsBound())
	{
		BindingHandles.Add(InputBindingLambda(OnStarted, ETriggerEvent::Started));
	}

	if (OnOngoing.IsBound())
	{
		BindingHandles.Add(InputBindingLambda(OnOngoing, ETriggerEvent::Ongoing));
	}

	if (OnCanceled.IsBound())
	{
		BindingHandles.Add(InputBindingLambda(OnCanceled, ETriggerEvent::Canceled));
	}

	if (OnCompleted.IsBound())
	{
		BindingHandles.Add(InputBindingLambda(OnCompleted, ETriggerEvent::Completed));
	}
}

void UDSInputAddBindingAsyncAction::Cancel()
{
	Super::Cancel();

	if (IsValid(Subsystem))
	{
		for (const FDSInputBindingEntryHandle& Handle : BindingHandles)
		{
			Subsystem->RemoveInputBinding(Handle);
		}
	}
}
