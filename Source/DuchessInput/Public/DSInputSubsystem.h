#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "InputTriggers.h"
#include "DSInputSubsystem.generated.h"

struct FDSInputAction;
struct FDSInputMapping;
class UDSInputConfig;

USTRUCT(BlueprintType)
struct FDSInputActionInfo
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	FInputActionValue Value;
	
	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	ETriggerEvent TriggerEvent = ETriggerEvent::None;
	
	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	FGameplayTag InputTag;
	
	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	float ElapsedProcessedTime = 0.f;

	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	float ElapsedTriggeredTime = 0.f;

	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	float LastTriggeredWorldTime = 0.0f;

	UPROPERTY(BlueprintReadOnly, meta=(AdvancedDisplay))
	TObjectPtr<const UInputAction> SourceAction = nullptr;
};

DECLARE_DELEGATE_OneParam(FOnInputBindingDelegate, const FDSInputActionInfo& ActionInfo);
DECLARE_DYNAMIC_DELEGATE_OneParam(FOnInputBindingDynamicDelegate, const FDSInputActionInfo&, ActionInfo);

struct FDSInputConfigEntry;
struct FDSInputMappingEntry;
struct FDSInputActionEntry;
struct FDSInputBindingEntry;

USTRUCT(BlueprintType)
struct FDSInputMappingEntryHandle
{
	GENERATED_BODY()

public:
	FDSInputMappingEntryHandle()
	{
	}

	[[nodiscard]] TSharedPtr<FDSInputMappingEntry> GetEntry() const { return MappingContextEntry; }

	[[nodiscard]] bool IsValid() const { return MappingContextEntry.IsValid(); }

	bool operator==(const FDSInputMappingEntryHandle& Other) const { return MappingContextEntry == Other.MappingContextEntry; }
	bool operator!=(const FDSInputMappingEntryHandle& Other) const { return !operator==(Other); }

	friend FORCEINLINE uint32 GetTypeHash(FDSInputMappingEntryHandle Handle)
	{
		return PointerHash(Handle.MappingContextEntry.Get());
	}

private:
	TSharedPtr<FDSInputMappingEntry> MappingContextEntry;

	friend class UDSInputSubsystem;

	FDSInputMappingEntryHandle(const TSharedPtr<FDSInputMappingEntry>& InMappingContextEntry)
		: MappingContextEntry(InMappingContextEntry)
	{
	}
};

template <>
struct TStructOpsTypeTraits<FDSInputMappingEntryHandle> : public TStructOpsTypeTraitsBase2<FDSInputMappingEntryHandle>
{
	enum
	{
		WithCopy = true,
		WithIdenticalViaEquality = true,
	};
};

USTRUCT(BlueprintType)
struct FDSInputActionEntryHandle
{
	GENERATED_BODY()

public:
	FDSInputActionEntryHandle()
	{
	}

	[[nodiscard]] TSharedPtr<FDSInputActionEntry> GetEntry() const { return ActionEntry; }

	[[nodiscard]] bool IsValid() const { return ActionEntry.IsValid(); }

	bool operator==(const FDSInputActionEntryHandle& Other) const { return ActionEntry == Other.ActionEntry; }
	bool operator!=(const FDSInputActionEntryHandle& Other) const { return !operator==(Other); }

	friend FORCEINLINE uint32 GetTypeHash(FDSInputActionEntryHandle Handle)
	{
		return PointerHash(Handle.ActionEntry.Get());
	}

private:
	TSharedPtr<FDSInputActionEntry> ActionEntry;

	friend class UDSInputSubsystem;

	FDSInputActionEntryHandle(const TSharedPtr<FDSInputActionEntry>& InActionEntry)
		: ActionEntry(InActionEntry)
	{
	}
};

template <>
struct TStructOpsTypeTraits<FDSInputActionEntryHandle> : public TStructOpsTypeTraitsBase2<FDSInputActionEntryHandle>
{
	enum
	{
		WithCopy = true,
		WithIdenticalViaEquality = true,
	};
};

USTRUCT(BlueprintType)
struct FDSInputBindingEntryHandle
{
	GENERATED_BODY()

public:
	FDSInputBindingEntryHandle()
	{
	}

	[[nodiscard]] TSharedPtr<FDSInputBindingEntry> GetEntry() const { return BindingEntry; }

	[[nodiscard]] bool IsValid() const { return BindingEntry.IsValid(); }

	bool operator==(const FDSInputBindingEntryHandle& Other) const { return BindingEntry == Other.BindingEntry; }
	bool operator!=(const FDSInputBindingEntryHandle& Other) const { return !operator==(Other); }

	friend FORCEINLINE uint32 GetTypeHash(FDSInputBindingEntryHandle Handle)
	{
		return PointerHash(Handle.BindingEntry.Get());
	}

private:
	TSharedPtr<FDSInputBindingEntry> BindingEntry;

	friend class UDSInputSubsystem;

	FDSInputBindingEntryHandle(const TSharedPtr<FDSInputBindingEntry>& InBindingEntry)
		: BindingEntry(InBindingEntry)
	{
	}
};

template <>
struct TStructOpsTypeTraits<FDSInputBindingEntryHandle> : public TStructOpsTypeTraitsBase2<FDSInputBindingEntryHandle>
{
	enum
	{
		WithCopy = true,
		WithIdenticalViaEquality = true,
	};
};

UCLASS()
class DUCHESSINPUT_API UDSInputSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	UDSInputSubsystem();

	static UDSInputSubsystem* Get(const UObject* ContextObject);

	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void AddInputConfig(const UDSInputConfig* InputConfig);
	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void RemoveInputConfig(const UDSInputConfig* InputConfig);

	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void AddInputMappingTag(UPARAM(meta=(Categories="InputMapping")) const FGameplayTag& InputMappingTag);
	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void RemoveInputMappingTag(UPARAM(meta=(Categories="InputMapping")) const FGameplayTag& InputMappingTag);

	UFUNCTION(BlueprintCallable, Category = "DSInput")
	FDSInputMappingEntryHandle AddInputMapping(UPARAM(meta=(Categories="InputMapping")) const FGameplayTag& InputMappingTag, const UInputMappingContext* InputMappingContext, int32 Priority = 0,
	                                           bool bRegisterWithSettings = true);
	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void RemoveInputMapping(FDSInputMappingEntryHandle Handle);

	UFUNCTION(BlueprintCallable, Category = "DSInput")
	FDSInputActionEntryHandle AddInputAction(UPARAM(meta=(Categories="InputAction")) FGameplayTag InputActionTag, const UInputAction* InputAction);
	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void RemoveInputAction(const FDSInputActionEntryHandle& Handle);


	UFUNCTION(BlueprintCallable, meta = (Bitmask, BitmaskEnum="/Script/EnhancedInput.ETriggerEvent"), Category = "DSInput")
	FDSInputBindingEntryHandle AddInputBinding(FGameplayTag InputActionTag, UEnhancedInputComponent* InputComponent, FOnInputBindingDynamicDelegate Delegate,
	                                           ETriggerEvent TriggerEvent = ETriggerEvent::Triggered);

	template <typename UserClass, typename MethodClass>
	FDSInputBindingEntryHandle AddInputBinding(const FGameplayTag& InputActionTag, UEnhancedInputComponent* InputComponent, UserClass* Object,
	                                           void (MethodClass::*ExecFunc)(const FDSInputActionInfo& ActionInfo), ETriggerEvent TriggerEvent = ETriggerEvent::Triggered)
	{
		FOnInputBindingDelegate WrapperDelegate;
		if (Object && ExecFunc)
		{
			WrapperDelegate.BindUObject(Object, ExecFunc);
		}

		return AddInputBinding(InputActionTag, InputComponent, MoveTemp(WrapperDelegate), TriggerEvent);
	}

	FDSInputBindingEntryHandle AddInputBinding(const FGameplayTag& InputActionTag, UEnhancedInputComponent* InputComponent, FOnInputBindingDelegate Delegate,
	                                           ETriggerEvent TriggerEvent = ETriggerEvent::Triggered);

	UFUNCTION(BlueprintCallable, Category = "DSInput")
	void RemoveInputBinding(const FDSInputBindingEntryHandle& Handle);

private:
	TMap<const UDSInputConfig*, TSharedPtr<FDSInputConfigEntry>> ConfigMap;

	FGameplayTagContainer MappingTags;

	typedef TArray<TSharedPtr<FDSInputMappingEntry>> FInputMappingEntryList;
	TMap<FGameplayTag, FInputMappingEntryList> MappingMap;

	typedef TArray<TSharedPtr<FDSInputActionEntry>> FInputActionEntryList;
	TMap<FGameplayTag, FInputActionEntryList> ActionMap;

	typedef TArray<TSharedPtr<FDSInputBindingEntry>> FInputBindingEntryList;
	TMap<FGameplayTag, FInputBindingEntryList> BindingMap;

	void UpdateMappingTags();

	FDSInputActionInfo CreateInputActionInfo(const FGameplayTag& InputActionTag, FInputActionInstance ActionInstance);
};
