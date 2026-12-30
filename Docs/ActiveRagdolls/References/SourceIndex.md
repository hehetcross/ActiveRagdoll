# ActiveRagdolls 레퍼런스 소스 색인

[개발 로드맵](../Roadmap.md) · [아키텍처](../Architecture.md) · [Unity 실행 순서](#order) · [어깨 반응](#reaction) · [발과 균형](#support) · [낙상](#fall) · [전체 파일 목록](#files) · [UE 5.8.4 대응 위치](#unreal)

**처음 읽을 곳은 `DynamicPoseSyncer.cs`의 605행과 `IKSolver.cs`의 325행이다.** 전자는 목표 본의 움직임을 물리 바디에 전달한다. 후자는 발의 접지와 자세 목표를 갱신한다. 참고 에셋은 계속 움직이거나 다시 일어날 수 있는 캐릭터를 다룬다. 이 프로젝트는 사망 연기를 이어받아 제한된 회복 시도 후 물리로 끝내는 데 필요한 부분을 골라 쓴다.

## 작업별 바로 찾기

| 해결할 질문 | 먼저 볼 위치 | 연결할 작업 |
|---|---|---|
| ABP에서 입력을 그대로 통과시키려면? | [UE 포즈 링크와 평가](#unreal) | [1단계](../Stages/01-ABP-Node.md) |
| 어깨가 뒤로 움직이던 속도를 어디서 얻나? | [목표 질량중심과 회전](#reaction) | [2단계](../Stages/02-Motion-Sampling.md) |
| 전신 속도와 팔다리의 상대 운동을 어떻게 구분하나? | [낙상 직전 속도 보존](#fall) | [3단계](../Stages/03-Physics-Handoff.md) |
| 원본의 마지막 10프레임이 실제 물리에 영향을 주나? | [목표 추종](#reaction)과 [UE 혼합](#unreal) | [4단계](../Stages/04-Animation-Blend.md) |
| 피격이나 발 디딤에서 힘이 두 번 들어가는가? | [충돌과 발 착지의 별도 경로](#reaction) | [5단계](../Stages/05-Shoulder-Reaction.md) |
| 어느 발을 언제 내딛고 언제 포기하나? | [무게중심과 지지발](#support), [낙상 해제](#fall) | [6단계](../Stages/06-Self-Balance.md) |
| 완전한 래그돌 뒤에 왜 다시 움직이나? | [기상 분기와 루트 추종](#fall) | [7단계](../Stages/07-Integration.md) |

### 조사 범위와 읽는 법

- Unity 기준 폴더는 `D:\MyUnProject\MyAssets_TEST\Assets\FrostPunchGames\Self-Balancing Active Ragdoll`이다. 아래 파일명만 적은 C# 경로는 이 폴더의 `Scripts/` 기준이다. 런타임 폴더 22개, Editor 1개, Demo 2개로 C# 파일 25개를 색인했다. 핵심 동작은 호출부까지, 주변 도구는 주요 진입점까지 살폈다.
- 행 번호는 1부터 센다. 예를 들어 `DynamicPoseSyncer.cs:189`는 파일의 189행이다. [전체 목록](#files)의 값은 조사한 파일 SHA-256의 앞 8자리다. 다른 판본이면 함수 이름을 먼저 찾고 호출부와 조건을 다시 대조한다.
- 소스에서 읽은 동작과 UE 적용 제안을 구분한다. Unity 씬·프리팹에서 실제로 활성화한 옵션, 스크립트 실행 순서 재정의, 동작 품질과 성능은 확인하지 않았다. 아래 시간·힘·길이 수치는 UE 기본값으로 옮기지 않는다.

<a id="order"></a>
## 1. 초기화와 물리 갱신 순서

`ActiveRagdollBrain.cs:49–55`에서 설정에 따라 `Reinitialize`를 부른다. 55–157행에서 물리용 Physical Rig, 목표 자세용 Ghost Rig와 선택적 Shadow Mimic을 찾고 Animator, 동기화, IK, 지지 관련 참조를 연결한다. `IKSolver.cs:357–405`는 다리와 골반을 초기화하고 StepManager에 다리를 등록한 뒤 낭떠러지 처리를 구성한다.

아래 순서는 각 스크립트에 선언된 `DefaultExecutionOrder` 기준이다. 순서가 다른 Unity 콜백을 하나의 직접 함수 호출로 보지 않는다.

| 기본 순서 | 파일과 시작 행 | 물리 갱신에서 하는 일 |
|---|---|---|
| −20 | `LedgeFallDynamics.cs:17,108` | 큰 단차로 추락하는지 먼저 판단한다. |
| −5 | `IKSolver.cs:7,292,325` | 이미 쓰러졌으면 건너뛴다. 골반과 균형 상태, 다리 포즈, 접지, 스텝, 다리 IK 순으로 갱신한다. |
| 20 | `PhysicsLevitator.cs:6,89` | 발 지지와 착지 상태를 읽고 높이·기울기 보정 및 감쇠를 적용한다. |
| 50 | `RoboticArmAnimator.cs:6,116` | 별도 팔 자세와 서보 동작을 처리한다. |
| 100 | `DynamicPoseSyncer.cs:381,605` | 생존·충돌 반응 갱신 후 목표 자세를 읽고 각 물리 본의 추종력을 적용한다. |

물리 동기화 객체가 없는 분기는 `IKSolver.cs:309–323`의 Update와 LateUpdate를 쓴다. 동기화 객체가 있는 FixedUpdate 경로에 이들을 추가로 실행한다고 가정하면 다리 목표가 두 번 갱신된다. UE에서는 물리 실행 순서 숫자를 복사하지 않고 메시 평가 완료, 물리 전 제어, 물리 후 결과 확인으로 분리한다.

<a id="reaction"></a>
## 2. 어깨 연기와 충격을 구분하는 세 가지 경로

| 입력 | 실제 호출과 데이터 | UE에서 참고할 부분 |
|---|---|---|
| 움직이는 목표 본 | `DynamicPoseSyncer.cs:605–625`의 FixedUpdate → 189–211행 `CaptureGhostState` → 213–275행 `ApplyPhysicsForces` | 현재 목표를 계속 읽고 제한된 힘으로 따라간다. 20프레임 장면에서 뒤 10프레임도 사용한다. |
| 물리 충돌 | 같은 파일 317–318행 충돌 전달 → 636–679행 `OnBoneCollision` → 340–375행 반응 그룹 또는 낙상 | 이미 발생한 충돌에서 읽는 값이다. 어깨 연기를 시작하는 데 실제 충돌을 요구하지 않는다. |
| 발 착지 | `LegController.cs:774–800`의 `PlantFoot` → `IKSolver.cs:539`의 `AddHipImpact` → `HipBodySolver.cs:245–294`의 `ApplyImpact` | 착지 때 골반을 흔드는 경로다. 함수 이름만으로 총상 피격 처리라고 판단하지 않는다. |

**무엇을 측정하는가.** `CaptureGhostState`는 물리 바디의 질량중심 오프셋을 목표 본에 적용한 뒤 위치 차로 속도를 얻는다. 국소 회전은 필요에 따라 보간한다. `ApplyAnchorForces`는 목표 속도와 현재 물리 속도의 차이 및 위치 오차를 사용하고 `ApplyDriveRotation`은 관절 회전 목표와 강성·감쇠를 다룬다. 단순히 가장 빠른 본 하나를 골라 충격을 주는 구조가 아니다.

**적용 차이.** 이 프로젝트의 초기 각속도와 감속 정점 보완은 별도 제안이다. 참고 코드의 회전 목표 보간을 각속도 계승의 증거로 쓰지 않는다. `DynamicPoseSyncer.cs:395–408`에는 위치 추종과 회전 구동의 가중치가 따로 있다. 계산 함수가 있다고 모든 장면에서 그 힘이 활성화된다고 단정할 수 없다.

<a id="support"></a>
## 3. 발과 균형 회복

| 순서 | 찾아갈 위치 | 관측과 설계에 주는 의미 |
|---|---|---|
| 기울기 | `IKSolver.cs:564–648`의 `UpdateDynamicBalanceState` | 상체 기울기와 불안정 상태를 긴급도로 바꾼다. 제자리 교정에서 발 디딤으로 넘어가는 단서다. |
| 중심 | `IKSolver.cs:650–675`의 `GetBalanceCenterWorld` | 물리 바디의 질량 가중 중심을 구한다. 유효 바디가 없으면 골반 또는 루트가 대체값이다. |
| 지면 | `LegController.cs:328` → `GroundDetector.cs:55,119,153,200` | 발밑 탐색, 충돌점·법선 처리, 미검출을 나눈다. 지면 후보와 실제 발에 하중이 실리는 상태를 구별한다. |
| 스텝 선택 | `IKSolver.cs:344` → `StepManager.cs:83,364–454` | 다리 신장, 비틀림, 균형 긴급도와 하중 이동을 고려한다. 시작 시 103행에서 발을 다시 붙일 수 있어 달리기 인계에 그대로 사용하면 안 된다. |
| 하중 이동 | `StepManager.cs:463–518` | 반대쪽 지지발과 움직일 발에서 무게중심까지의 좌우 거리를 비교한다. 이 값은 지지면 전체나 실제 접촉력을 나타내지 않는다. |
| 발 떼기 | `StepManager.cs:454–461` → `LegController.cs:804–806` → `FootGlueStateMachine.cs:50` | 요청해도 발 분리가 거절될 수 있다. UE의 회복 횟수는 실제 스텝 시작이 확정될 때 차감한다. |
| 자세 적용 | `LegController.cs:400,1024–1036` → `TwoBoneIK.cs:87` | 발 목표와 회전을 다리 관절에 푼다. 직접 바디에 충격을 주는 부분과 구별한다. |
| 높이와 직립 | `PhysicsLevitator.cs:108,166,189,246` | 지지발 수, 착지, 수직 높이와 기울기 보정이 분리된다. UE에서는 공중 부양력이 발 접촉을 대신하지 않게 한다. |

<a id="fall"></a>
## 4. 넘어지는 순간과 기상 분기

- **낙상 판단** — `DynamicPoseSyncer.cs:882–953`의 `CalculateStability`는 낮은 위치의 바디로 지지 중심을 근사하고 지면 거리, 무게중심 기울기, 발 주변 바디와 목표의 이격을 검사한다. 636–679행에는 하퇴 충돌과 휩쓸림에 대한 별도 경로가 있다.
- **구동 해제** — 같은 파일 955–993행 `FallOver`는 앵커·회전 구동과 지지 영향을 내리고 애니메이터 및 발 고정을 해제한다. `IKSolver.cs:292–301`은 이미 쓰러진 경우 다리 계산을 건너뛴다. 같은 갱신에 발을 다시 붙이지 않는 것이 핵심이다.
- **운동 보존** — `LedgeFallDynamics.cs:290–317`에서 `CaptureMomentum` → `FallOver` → `ApplyPreservedMomentum` 순으로 이어진다. 318–423행은 전신 속도와 팔다리의 상대 운동, 각속도를 구분해 제한한다. 이는 이미 시뮬레이션 중인 몸을 다룬다. 최초 애니메이션 속도 계산은 [2단계](../Stages/02-Motion-Sampling.md)에서 따로 검증한다.
- **기상과 루트** — `DynamicPoseSyncer.cs:790–800,995,1056–1065`는 자동 기상 설정과 앞뒤 방향별 기상 클립을 다룬다. `RagdollRootFollower.cs:21–45`는 쓰러진 동안 부모 이동을 멈춘다. 이번 사망 경로는 기상 분기를 사용하지 않으며 월드 물리 위치를 캐릭터가 다시 덮어쓰지 않게 한다.

<a id="files"></a>
## 5. Unity 파일별 진입점

파일명은 기본적으로 `Scripts/` 아래에 있다. 다른 폴더의 파일은 기준 폴더로부터의 경로를 표시했다. 함수의 시작 행 또는 주요 분기를 표시한다.

| 파일 | 찾아볼 함수와 행 | 역할 | SHA-256 앞 8자리 |
|---|---|---|---|
| `ActiveRagdollBrain.cs` | Reinitialize 55, ApplyProfile 201, SetupEverything 245 | 리그 연결, 설정 전파, 구성 작업 | BB7AABA0 |
| `DynamicPoseSyncer.cs` | CaptureGhostState 189, FixedUpdate 605, FallOver 955 | 본별 목표 추종, 충돌, 낙상 | 19816AF8 |
| `FootGlueStateMachine.cs` | TryAttach 41, TryDetach 50 | 발 고정과 재부착 대기 | 3CD9A6D1 |
| `GhostController.cs` | FixedUpdate 51, HandleMovement 124 | 쓰러지거나 기상 중이면 이동 입력을 양보 | A8292E71 |
| `GroundDetector.cs` | Update 55, ProcessHit 153 | 발밑 지면 탐색과 정렬 | DAA349E7 |
| `HangingStateMachine.cs` | Update 29 | 접지와 공중 상태의 전환 | 6C392DE4 |
| `HipBodySolver.cs` | ApplyImpact 245, Process 296 | 골반 반응과 상체 조정 | C81E2723 |
| `IKDataStructures.cs` | LegSetup 6, GetLegLength 22 | 다리 구성과 길이 | F4B66EFC |
| `IKSolver.cs` | RunIKPass 325, GetBalanceCenterWorld 650 | 다리 처리 순서와 균형 정보 | B51CBCCD |
| `LedgeFallDynamics.cs` | ShouldEnterHighDropFall 202, CaptureMomentum 318 | 단차 추락과 속도 보존 | 5B026B17 |
| `LegController.cs` | UpdateIK 400, TriggerStep 804, ApplyIK 1024 | 한 다리의 발 떼기, 이동, 착지 | 0A9C68DB |
| `PhysicsLevitator.cs` | ApplyHoverForce 189, StabilizeUpright 246 | 높이와 직립 보정 | D1AF5F94 |
| `RagdollCollisionSensor.cs` | OnCollisionStay 9, OnCollisionExit 14 | 접촉 유무 표시. 충격량 경로와 구분 | EA97338F |
| `RagdollRootFollower.cs` | LateUpdate 21 | 골반 추종과 낙상 중 부모 이동 제한 | A6FB523F |
| `RagdollTuningProfile.cs` | 프로필 필드 8–78 | 질량, 구동, 높이, 보행, 팔 설정 | 714D37B0 |
| `RoboticArmAnimator.cs` | FixedUpdate 116, ApplyShoulderPose 201 | 팔과 어깨의 절차적 목표 | 809641DA |
| `ShadowRigFollower.cs` | LateUpdate 10 | 물리 본을 표시용 본에 복사 | BC8E12AA |
| `SimpleRagdollBuilder.cs` | InitializeRagdoll 67, BindArticulations 227 | 콜라이더와 관절 생성. UE에서는 기존 Physics Asset 사용 | 4438EF28 |
| `StepManager.cs` | Tick 83, GetWeightShiftReadiness 463 | 다리 선택과 하중 이동 | 5C236C94 |
| `SweepHazard.cs` | 설정 필드 7–9 | 하퇴를 휩쓰는 충돌의 기준과 배율 | 6E955E4F |
| `TwoBoneIK.cs` | Solve 87, SolveTwoBoneIK 97 | 두 관절 IK 풀이 | 85D501D8 |
| `WaypointFollower.cs` | FixedUpdate 98, ResolveWaypoint 251 | 이동 시연용 경로 추종 | EC3777B8 |
| `Editor/ActiveRagdollBrainEditor.cs` | OnInspectorGUI 83, DrawCuratedDashboardContent 142 | 설정 편집과 항목 묶음 | D4EECFAF |
| `Demo/Scripts/InfinitSwing.cs` | FixedUpdate 12 | 움직이는 물체의 속도 보완. 클래스명은 InfiniteSwing | 3EE8CF24 |
| `Demo/Scripts/ObjectRotator.cs` | Update 11 | 물체 회전 시연 | 474BE34E |

저장된 설정 예시는 `CharacterProfiles/DefaultProfile.asset` 15–35행(38DA4539)이다. 선언 기본값, 저장된 프로필 값, 실제로 적용된 값은 구분한다. 예를 들어 구동 강성과 감쇠는 `ActiveRagdollBrain.cs:201`의 적용 경로와 함께 확인한다.

<a id="unreal"></a>
## 6. UE 5.8.4에서 대응하는 위치

기준은 로컬 `C:\Users\KMH\Epic Games\UE_5.8\Engine`의 CL 58902052다. 첫 표의 파일은 `Source/Runtime/`, 두 번째 표는 `Plugins/Animation/PhysicsControl/Source/PhysicsControl/`에서 찾는다.

| 엔진 파일 | 행과 확인할 내용 |
|---|---|
| `Engine/Classes/Animation/AnimNodeBase.h` | 345 포즈·곡선·속성의 임시 수명, 686 로컬 FPoseLink, 703 컴포넌트 공간 링크 |
| `AnimGraphRuntime/Private/AnimNodes/AnimNode_ApplyAdditive.cpp` | 15, 27, 34, 71부터 입력의 초기화·캐시·업데이트·평가를 확인한다. 가산을 적용하지 않는 분기가 빈 노드의 참고점이다. |
| `AnimGraphRuntime/Public/AnimNodes/AnimNode_SequenceEvaluator.h` | 35–85 명시적 재생 시각, 시간 이동 시 Notify·루트 모션, 동기화 그룹 예외 |
| `Engine/Private/Animation/AnimNode_SequencePlayer.cpp` | 24–41 재생 위치와 길이, 99–104 배속 처리, 120부터 실제 평가 시각 |
| `AnimGraphRuntime/Private/BoneControllers/AnimNode_RigidBody.cpp` | 1049–1065 GetPhysicsAssetToBeUsed에서 노드의 재정의 자산과 메시 자산을 구분한다. |
| `Engine/Private/Components/SkeletalMeshComponent.cpp` | 3181 PostAnimEvaluation, 4980 CompleteParallelAnimationEvaluation. 병렬 평가 완료 시점 확인 |
| `Engine/Private/SkeletalMeshComponentPhysics.cpp` | 1783 SetAllBodiesPhysicsBlendWeight, 3419 EndPhysicsTickComponent. 바디 가중치 설정과 물리 종료 경로 |
| `Engine/Private/PhysicsEngine/PhysAnim.cpp` | 145 PerformBlendPhysicsBones, 225–228 본과 바디 대응, 302 물리 비중 강제, 344–374 혼합과 부모 변환 적용. 독립 바디가 없는 본의 로컬 변환을 확인한다. |

| Physics Control 파일 | 행과 확인할 내용 |
|---|---|
| `Private/PhysicsControlComponent.cpp` | 78 물리 전 틱, 170–187 TickComponent에서 캐시 갱신 후 제어 갱신 |
| `Public/PhysicsControlComponent.h` | 64–80 수동 갱신 전제, 179 메시에서 제어 생성 |
| `Private/PhysicsControlPoseData.cpp` | 45부터 메시의 컴포넌트 공간 자세와 월드 변환으로 목표를 갱신한다. 최초 생성한 표본의 이전·현재 자세는 같다. |
| `Private/PhysicsControlComponentImpl.cpp` | 357 캐시로 초기화, 384 메시 선행 조건, 437–495 Modifier 등록 시 가중치 변경과 제거 시 복원 범위 |
| `Private/PhysicsControlComponentImpl.cpp` | 519–614 내부 애니메이션 목표와 명시적 목표의 결합. 같은 목표를 두 번 공급하지 않는다. |
| `Public/PhysicsControlData.h` | 857–859 명시적 TargetAngularVelocity의 단위는 회전/초다. 바디 속도 rad/s와 구분한다. |
| `Private/AnimNode_RigidBodyWithControl.cpp` | 479 평가 진입, 566–600 속도 인계, 639–881 시뮬레이션과 출력, 1681 주변 물체 수집. 월드 물리 경로와 비교할 때 본다. |

**가중치를 바꿨는데도 바로 쓰러진다면** 먼저 `PhysicsControlComponentImpl.cpp:467`에서 초기 가중치를 누가 쓰는지, 다음으로 `PhysAnim.cpp:302`에서 강제 혼합이 켜졌는지 확인한다. **물리가 끝났는데도 손가락이 움직인다면** 같은 파일의 225–228행과 367–374행에서 개별 바디 없는 본을 확인한다. 둘 다 [4단계의 최종 메시 시험](../Stages/04-Animation-Blend.md)으로 판별한다.
