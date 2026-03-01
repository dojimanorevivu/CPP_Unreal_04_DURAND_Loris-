// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Health.h"
#include "Turret.generated.h"

UCLASS()
class DM4_API ATurret : public AActor, public IHealth
{
	GENERATED_BODY()
	
public:	
	ATurret();

	virtual void Tick(float DeltaTime) override;

	void TakeDamage_Implementation(int Amount);


protected:
	virtual void BeginPlay() override;	

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	UStaticMeshComponent* MeshTurret;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	UStaticMeshComponent* MeshCanon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	int Health; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	int Damage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	float DetectionRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Turret")
	float ShootInterval;

	FTimerHandle FireTimerHandle;


private : 
	void Shoot();
};
