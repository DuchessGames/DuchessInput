#pragma once

#include "CoreMinimal.h"
#include "DSInputSubsystem.h"
#include "InputTriggers.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DSInputFunctionLibrary.generated.h"

UCLASS()
class DUCHESSINPUT_API UDSInputFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject"), Category = "Input")
	static FDSInputBindingEntryHandle AddInputBinding(UObject* WorldContextObject, UPARAM(meta=(Categories="InputAction")) FGameplayTag InputActionTag, FOnInputBindingDynamicDelegate Delegate,
	                                                  ETriggerEvent TriggerEvent = ETriggerEvent::Triggered);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject"), Category = "Input")
	static void RemoveInputBinding(UObject* WorldContextObject, const FDSInputBindingEntryHandle& Handle);

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject"), Category = "Input")
	static void FindInputComponentAndSubsystem(UObject* WorldContextObject, UEnhancedInputComponent*& InputComponent, UDSInputSubsystem*& Subsystem);
	
};
