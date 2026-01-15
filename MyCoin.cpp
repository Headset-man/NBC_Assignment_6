// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCoin.h"
#include "GameFramework/Character.h"

// Sets default values
AMyCoin::AMyCoin()
{

	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject <UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	StaticMeshComp->SetGenerateOverlapEvents(true);
	StaticMeshComp->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	RotationSpeedYaw = 90.f;

	static ConstructorHelpers::FObjectFinder<UStaticMesh>
		MeshAsset(TEXT("/Game/Fab/GameDev_Starter_Kit_-_Platformer__Free_Edition_/Collectible_Coin_01.Collectible_Coin_01"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

}

void AMyCoin::BeginPlay()
{
	Super::BeginPlay();

	StaticMeshComp->OnComponentBeginOverlap.AddDynamic(this, &AMyCoin::OnOverlapBegin);
}

void AMyCoin::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (OtherActor && OtherActor != this)
	{
		if (OtherActor->IsA(ACharacter::StaticClass()))
		{
			Destroy();
		}
	}
}


void AMyCoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddActorLocalRotation(FRotator(0.f, RotationSpeedYaw * DeltaTime, 0.f));
}

