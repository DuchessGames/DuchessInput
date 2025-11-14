// Fill out your copyright notice in the Description page of Project Settings.


#include "DSInputFunctionLibrary.h"

#include "EnhancedInputComponent.h"

FDSInputBindingEntryHandle UDSInputFunctionLibrary::AddInputBinding(UObject* WorldContextObject, FGameplayTag InputActionTag, FOnInputBindingDynamicDelegate Delegate,
                                                                    ETriggerEvent TriggerEvent)
{
	UEnhancedInputComponent* InputComponent;
	UDSInputSubsystem* Subsystem;

	FindInputComponentAndSubsystem(WorldContextObject, InputComponent, Subsystem);

	if (!InputComponent || !Subsystem)
	{
		return FDSInputBindingEntryHandle();
	}

	return Subsystem->AddInputBinding(InputActionTag, InputComponent, Delegate, TriggerEvent);
}

void UDSInputFunctionLibrary::RemoveInputBinding(UObject* WorldContextObject, const FDSInputBindingEntryHandle& Handle)
{
	UEnhancedInputComponent* InputComponent;
	UDSInputSubsystem* Subsystem;

	FindInputComponentAndSubsystem(WorldContextObject, InputComponent, Subsystem);

	if (!InputComponent || !Subsystem)
	{
		return;
	}

	Subsystem->RemoveInputBinding(Handle);
}

void UDSInputFunctionLibrary::FindInputComponentAndSubsystem(UObject* WorldContextObject, UEnhancedInputComponent*& InputComponent, UDSInputSubsystem*& Subsystem)
{
	InputComponent = nullptr;
	Subsystem = nullptr;
	
	AActor* Actor = Cast<AActor>(WorldContextObject);
	
	if (!Actor)
	{
		if (UActorComponent* Component = Cast<UActorComponent>(WorldContextObject))
		{
			Actor = Component->GetOwner();
		}
	}

	if (!Actor)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Actor);

	if (!PC)
	{
		if (APawn* Pawn = Cast<APawn>(Actor))
		{
			PC = Cast<APlayerController>(Pawn->GetController());
		}
	}

	if (!PC)
	{
		return;
	}
	
	InputComponent =  Cast<UEnhancedInputComponent>(PC->InputComponent);
	Subsystem = ULocalPlayer::GetSubsystem<UDSInputSubsystem>(PC->GetLocalPlayer());
}

