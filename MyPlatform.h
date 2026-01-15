// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyPlatform.generated.h"

UCLASS()
class ASSIGNMENT_6_API AMyPlatform : public AActor
{
	GENERATED_BODY()
	
public:	

	AMyPlatform();

protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Component")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Component")
	UStaticMeshComponent* StaticMeshComp;

	FTimerHandle DestroyTimerHandle;
	FTimerHandle MoveTimerHandle;

	UFUNCTION()
	void DestroyPlatform();

	UFUNCTION()
	void MovePlatform();


public:

	virtual void Tick(float DeltaTime) override;

	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Movement|Translation")
	float MoveSpeed = 300.f;
	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Movement|Translation")
	float MaxRange;
	UPROPERTY (EditAnywhere, BlueprintReadWrite, Category = "Movement|Rotation")
	FRotator RotationSpeed;

private:
	FVector StartLocation;
	int32 MoveDirection;


};
