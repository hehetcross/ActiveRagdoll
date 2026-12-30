#pragma once

#include "Animation/AnimNodeBase.h"
#include "AnimNode_ActiveRagdolls.generated.h"

USTRUCT(BlueprintInternalUseOnly)
struct ACTIVERAGDOLLSRUNTIME_API FAnimNode_ActiveRagdolls : public FAnimNode_Base
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Links, meta = (DisplayName = "Start Pose"))
	FPoseLink StartPose;

	virtual void Initialize_AnyThread(const FAnimationInitializeContext& Context) override;
	virtual void CacheBones_AnyThread(const FAnimationCacheBonesContext& Context) override;
	virtual void Update_AnyThread(const FAnimationUpdateContext& Context) override;
	virtual void Evaluate_AnyThread(FPoseContext& Output) override;
	virtual void GatherDebugData(FNodeDebugData& DebugData) override;
};
