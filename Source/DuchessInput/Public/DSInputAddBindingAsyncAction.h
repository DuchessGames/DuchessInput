
#pragma once

#include "CoreMinimal.h"
#include "DSInputSubsystem.h"
#include "Engine/CancellableAsyncAction.h"
#include "DSInputAddBindingAsyncAction.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInputBindingDynamicMulticastDelegate, const FDSInputActionInfo&, ActionInfo);

UCLASS(BlueprintType)
class DUCHESSINPUT_API UDSInputAddBindingAsyncAction : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))
	static UDSInputAddBindingAsyncAction* AddInputBinding(UObject* WorldContextObject, UPARAM(meta=(Categories="InputAction")) FGameplayTag InputActionTag);

	virtual void Activate() override;
	virtual void Cancel() override;

	UPROPERTY(BlueprintAssignable)
	FOnInputBindingDynamicMulticastDelegate OnTriggered;

	UPROPERTY(BlueprintAssignable)
	FOnInputBindingDynamicMulticastDelegate OnStarted;

	UPROPERTY(BlueprintAssignable)
	FOnInputBindingDynamicMulticastDelegate OnOngoing;

	UPROPERTY(BlueprintAssignable)
	FOnInputBindingDynamicMulticastDelegate OnCanceled;

	UPROPERTY(BlueprintAssignable)
	FOnInputBindingDynamicMulticastDelegate OnCompleted;

private:
	FGameplayTag ActionTag;
	UEnhancedInputComponent* InputComponent = nullptr;
	UDSInputSubsystem* Subsystem = nullptr;
	TArray<FDSInputBindingEntryHandle> BindingHandles;
};
