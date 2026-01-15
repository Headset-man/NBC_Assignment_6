// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlatform.h"

// Sets default values
AMyPlatform::AMyPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject <UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> 
		MeshAsset(TEXT("/Game/Fab/GameDev_Starter_Kit_-_Platformer__Free_Edition_/3D_Tile_Top_01.3D_Tile_Top_01"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	RotationSpeed = FRotator(0.f, 90.f, 0.f);
	MoveSpeed = 200.f;
	MaxRange = 400.f;
	MoveDirection = 1;

}

void AMyPlatform::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	
	GetWorld()->GetTimerManager().SetTimer(DestroyTimerHandle, this, &AMyPlatform::DestroyPlatform, 5.0f, false);

	GetWorld()->GetTimerManager().SetTimer(MoveTimerHandle, this, &AMyPlatform::MovePlatform, 2.0f, true);
}


void AMyPlatform::DestroyPlatform()
{
	Destroy();
}

void AMyPlatform::MovePlatform() 
{ 
	FVector NewLocation = GetActorLocation(); NewLocation.X += FMath::RandRange(-200.f, 200.f); SetActorLocation(NewLocation); 
}


void AMyPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	AddActorLocalRotation(RotationSpeed * DeltaTime);

	FVector CurrentLocation = GetActorLocation();
	CurrentLocation.X += MoveDirection * MoveSpeed * DeltaTime;
	SetActorLocation(CurrentLocation);

	float DistanceMoved = FVector::Dist(StartLocation, CurrentLocation);
	if (DistanceMoved >= MaxRange)
	{
		MoveDirection *= -1;
	}

}

