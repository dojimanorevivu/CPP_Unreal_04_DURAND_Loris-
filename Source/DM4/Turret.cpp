// Fill out your copyright notice in the Description page of Project Settings.


#include "Turret.h"

ATurret::ATurret()
{
	PrimaryActorTick.bCanEverTick = true;

	// initialisation

	Health = 100;
	Damage = 20;
	DetectionRange = 2000.f;
	ShootInterval = 1.f;

	// corps de la tourelle

	MeshTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshTurret"));
	RootComponent = MeshTurret;
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> cubeMesh(TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	if (cubeMesh.Succeeded())
		MeshTurret->SetStaticMesh(cubeMesh.Object);

	// canon de la tourelle

	MeshCanon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshCanon"));
	MeshCanon->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> cylinderMesh(TEXT("/Game/LevelPrototyping/Meshes/SM_Cylinder.SM_Cylinder"));
	if (cylinderMesh.Succeeded())
		MeshCanon->SetStaticMesh(cylinderMesh.Object);

	MeshCanon->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
	MeshCanon->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.5f));
	MeshCanon->SetRelativeLocation(FVector(0.0f, 50.f, 50.f));

}

// Called when the game starts or when spawned
void ATurret::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(
		FireTimerHandle,
		this,
		&ATurret::Shoot,
		ShootInterval,
		true 
	);
}

// Called every frame
void ATurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void ATurret::TakeDamage_Implementation(int Amount)
{
	if (Amount >= Health)
	{
		Destroy(); 
	}	
}


void ATurret::Shoot()
{
	if (MeshCanon == nullptr)
		return;

	UWorld* World = GetWorld();
	if (World == nullptr)
		return;

	FHitResult Hit;

	FVector Start = MeshCanon->GetComponentLocation();
	FVector End = Start + MeshCanon->GetUpVector() * DetectionRange;

	DrawDebugSphere(World, Start, 8.f, 12, FColor::Blue, false, 1.f);
	DrawDebugSphere(World, End, 8.f, 12, FColor::Green, false, 1.f);

	ECollisionChannel Channel(ECC_Visibility);

	const FCollisionQueryParams TraceParams(FName(TEXT("TurretFireTrace")), false, this);
	//TraceParams.AddIgnoredActor(this);

	if (World->LineTraceSingleByChannel(OUT Hit, Start, End, Channel, TraceParams))
	{
		AActor* HitActor = Hit.GetActor();

		if (HitActor != nullptr && HitActor->Implements<UHealth>())
		{
			IHealth::Execute_TakeDamage(HitActor, Damage);
		}
	}

	// debug

	DrawDebugLine(World, Start, End, FColor::Red, false, ShootInterval * 0.2f, 0, 2.0f);

}

