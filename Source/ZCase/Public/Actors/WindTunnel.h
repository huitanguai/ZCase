// yourenyouyu

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Characters/ZCCharBase.h"
#include "WindTunnel.generated.h"

class AZCCharBase;
class UBoxComponent;

UCLASS()
class ZCASE_API AWindTunnel : public AActor
{
	GENERATED_BODY()
	
public:	
	AWindTunnel();

	//ExposeOnSpawn：这个元数据表示该属性在通过蓝图或 C++ 代码生成（spawn）对象时可以进行初始化。
	// 也就是说，当你使用 SpawnActor 函数生成这个类的实例时，可以直接为这个属性传递初始值，而不必先生成对象后再手动设置属性。
	//用途：方便地在生成对象时给属性赋值，减少后续代码中显式设置属性的需求。
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
	bool bTemporaryWT = false;

	UPROPERTY(EditAnywhere)
	AZCCharBase* PlayerRef = nullptr;

	UPROPERTY(EditAnywhere)
	UBoxComponent* Box;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, 
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
