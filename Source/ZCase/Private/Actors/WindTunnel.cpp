// yourenyouyu


#include "Actors/WindTunnel.h"
#include "Components\BoxComponent.h"

AWindTunnel::AWindTunnel()
{
	PrimaryActorTick.bCanEverTick = true;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	Box->SetupAttachment(RootComponent);
	// 绑定回调事件
	Box->OnComponentBeginOverlap.AddDynamic(this, &AWindTunnel::OnOverlapBegin);
	Box->OnComponentEndOverlap.AddDynamic(this, &AWindTunnel::OnOverlapEnd);
}

void AWindTunnel::BeginPlay()
{
	Super::BeginPlay();
	
	if (bTemporaryWT)
	{
		// InitialLifeSpan在BeginPlay后无效，必须使用SpawnActorDeferred指令
		//InitialLifeSpan = 30.0f;
	}
}

void AWindTunnel::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PlayerRef == nullptr) return;

	if (PlayerRef->CurrentMT != EMovementTypes::MT_Gliding) return;

	FVector LocalUpVec = GetActorUpVector() * 10.0f;
	PlayerRef->AddActorWorldOffset(LocalUpVec);
}

void AWindTunnel::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	PlayerRef = Cast<AZCCharBase>(OtherActor);
}

void AWindTunnel::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	PlayerRef = nullptr;
}

