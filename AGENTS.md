# ActiveRagdoll 작업 지침

한국어로 결론부터 답하고 관측과 예상을 구분한다. 결과에 영향을 주는 결함·미확인 사항과 사용자 지시 없이 내린 중요 결정은 최종 답변에도 적는다.

## 작업 범위와 진행

- 최신 사용자 승인·정정·중단·보류를 우선한다. 분석·리뷰는 읽기 전용이며 수정은 승인 범위로 한정한다.
- 목표, 공개 API와 Blueprint 계약, 저장 호환성, 공유 상태의 소유권·수명, 시스템 의존성의 큰 변경과 새 전역 접근점, 보호 설정 변경, 파괴적 작업은 먼저 확인한다. 독립적으로 가능한 작업은 계속한다.
- 과거 기록·스킬·배정표로 권한을 넓히지 않는다. 외부 전송·실행은 승인된 대상과 자료 범위에서만 진행한다. 자격 증명은 전달하지 않는다.
- 이 파일과 `ActiveRagdoll.uproject`가 있는 저장소 루트를 기준으로 삼는다. 공통 절차는 바로 아래 `AgentWorkflow/`에 있다. 호스트·프로필·현재 작업 경계와 실제 프로젝트 파일을 확인한다. 여러 담당자가 같은 파일을 편집할 때는 사용자에게 먼저 확인한다.

## Unreal Engine C++ 작업

[작업 절차](AgentWorkflow/WORKFLOW.md)에서 관련 절만 읽는다. .uproject와 연결된 엔진, 모듈 및 빌드 타깃을 실제 파일로 확인한다. 프로젝트가 아직 없으면 추정한 에디터 타깃으로 빌드를 시도하거나 임의로 프로젝트를 생성하지 않는다.

- [검증과 복구](AgentWorkflow/Verification/VERIFICATION_AND_RECOVERY.md) · [화면 및 입력](AgentWorkflow/Verification/SCREEN_GATE.md)
- [독립 검토](AgentWorkflow/Verification/REVIEW_PROTOCOL.md) · [검증 사례](AgentWorkflow/Cases/README.md) · [기록과 인계](AgentWorkflow/TASK_RECORDS_AND_HANDOFFS.md)

## 역할 배정과 독립 검토

root는 작업 시작 시 [직접 수행과 위임 기준](AgentWorkflow/ModelRouting/MODEL_ROUTING_Codex.md#직접-수행과-위임)과 [검토 적용 기준](AgentWorkflow/Verification/REVIEW_PROTOCOL.md#독립-검토-선택)을 읽고 목표·산출물·검수 조건을 정한다. 설계와 계획 확정, 배정과 조정, 중요한 기술 판단, 통합과 최종 인수는 root가 맡는다.

**사용자가 매번 분업을 요청하지 않아도 root가 담당자를 배정한다.** 짧은 질문·한정 검색과 인계 비용이 더 큰 국소 작업은 직접 처리한다. 넓은 조사, 분리 가능한 구현과 시험, 독립 검토는 [역할별로 위임](AgentWorkflow/WORKFLOW.md#역할-계약과-위임)한다. 제품 코드와 회귀 시험을 독립적으로 작성할 수 있으면 서로 다른 담당자에게 맡긴다. 공통 지침은 한 명이 편집한다.

담당자 생성·교체와 승인된 외부 작업의 배정은 root만 한다. 배정 전후에 실제 모델·추론 수준·권한을 확인한다. 하위 담당자는 정해진 범위에서 방법을 선택하고 [교정과 재검증](AgentWorkflow/WORKFLOW.md#교정과-재검증)을 직접 인계한다. 위임으로 승인 범위를 넓히지 않는다.

하위 역할은 [회사용 Codex 역할 파일](AgentWorkflow/ModelRouting/MODEL_ROUTING_Codex.md#회사용-역할-파일)의 계약을 따른다. `uear_*` 프리셋은 대상 경로와 모델·권한이 맞을 때만 쓴다. 다른 경로 전용이면 그 프리셋을 호출하지 않는다. [대체 배정](AgentWorkflow/ModelRouting/MODEL_ROUTING_Codex.md#2-정책과-실제-실행의-구분)에 따라 새 `default` 문맥에 역할별 모델·추론 수준과 현재 프로젝트의 업무·권한을 명시한다. 회사용 홈이 아닌 다른 프로필이나 프로젝트에서 설정을 가져오지 않는다.

root는 필요한 독립 설계·계획 검토, 구현 후 리뷰, 배정 문서 검토와 재검토를 **Astra xhigh** 전용 검토자에게 맡긴다. [배정과 실행 확인](AgentWorkflow/ModelRouting/MODEL_ROUTING_Codex.md#독립-검토자-배정)에 따라 별도 읽기 전용 문맥을 사용한다. 배정 문서 변경은 규모와 관계없이 독립 검토한다.

코드 구현은 규모와 관계없이 [독립 리뷰와 완료 보고](AgentWorkflow/Verification/REVIEW_PROTOCOL.md#독립-리뷰와-완료-보고)를 따른다. root가 직접 구현한 경우도 같다. 리뷰 전에는 구현 담당자가 검토를 요청할 수 있지만 완료를 선언할 수 없다. 필수 검토나 인수 조건을 확인하지 못하면 해당 판정을 보류하고 필요한 증거를 적는다.

## 스킬

현재 프로젝트의 목표·검수 기준에 맞춰 [필요한 pstack 기법](AgentWorkflow/SKILLS_AND_TOOLS.md#pstack-원본-선택)을 선택한다. Codex는 [자동 선택 제외 범위](AgentWorkflow/ModelRouting/MODEL_ROUTING_Codex.md#pstack-선택-범위)를 지킨다. 필요한 원문이 없거나 호출에 실패할 때만 [진단](AgentWorkflow/SKILLS_AND_TOOLS.md#pstack-호출-실패)한다.

**pstack 원본 경로.** 회사용 홈을 확인한 뒤 `$env:CODEX_HOME\cache\activeragdolls\pstack\0.15.51\skills`를 기준으로 선택한 기법의 `<스킬명>\SKILL.md`를 읽는다. 세션 스킬 목록에 없어도 이 경로에서 필요한 원문을 직접 확인한다. 경로가 없으면 같은 pstack 캐시의 버전 폴더를 확인한 뒤 위 진단 절차를 따른다.

## 검증과 Git

수정 후 root는 [최종 인수 기준](AgentWorkflow/Verification/REVIEW_PROTOCOL.md#최종-인수)에 따라 요구별 근거와 관련 코드·문서·시험의 일치 여부를 확인한다. 실행한 빌드와 시험, 실행하지 못한 항목, 남은 위험을 구분한다. 열린 에디터의 미저장 작업을 보존하고 승인된 화면 입력은 예고한다.

Git 저장소라면 전후 루트·HEAD·상태를 대조하고 사용자와 타인의 변경을 보존한다. 별도 worktree·브랜치 생성과 checkout 전환, pull·stash·rebase·이력 재작성·강제 push는 금지한다. 하위 담당자는 커밋하지 않는다.

승인된 게시 작업은 root가 자기 변경만 경로별로 stage하고 전체 staged diff를 확인한다. 커밋 제목은 최근 형식을 참고해 한국어로 쓰고 확인된 작업 ID만 붙인다. push 전에 원격 URL·추적 브랜치·미게시 커밋과 경로를 확인한다. 다른 변경이 섞이거나 목적지가 불명확하면 게시를 보류한다.

## 반박에 대한 규칙
사용자가 당신의 작업에 이의를 제기하면, 피드백의 타당성을 평가하세요. 당신의 논리가 여전히 타당하다면 이를 방어하세요.
확신이 없다면 더 조사하고, 당신이 틀렸다면 구체적인 실수를 인정하고 바로잡으세요.

## 작업 진행 저해 요인에 대한 규칙
선택한 접근 방식이 작업 중단이나 일시 중지를 초래하는 장애물을 만들면, 사용자의 지시나 적용 가능한 정책, 또는 실제 기술적 의존관계가 그 상태를 별도로 요구하지 않는 한,
작업 범위 내에서 접근 방식을 바꾸고 계속 진행하세요.

## 장시간 작업에 대한 규칙
작업을 진행하는 동안 대략 60초마다 간단한 진행 상황설명을 보내도록 하세요. 현재 진행중인 단계가 끝난 뒤 자연스러운 시점에 진행상황을 보내세요. 그런다음 작업을 계속하세요.
