// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyCoin.generated.h"

UCLASS()
class ASSIGNMENT_6_API AMyCoin : public AActor
{
	GENERATED_BODY()
	
public:	
	
	AMyCoin();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Rotation")
	FRotator RotationSpeed;

protected:

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin|Rotation")
	float RotationSpeedYaw;

	UFUNCTION() void OnOverlapBegin
	(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


};
