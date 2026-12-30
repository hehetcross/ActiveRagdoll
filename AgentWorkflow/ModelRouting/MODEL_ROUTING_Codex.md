# ActiveRagdoll 모델 배정 정책

Codex에서 위임·중요 판단·화면 Gate·긴 실행이 필요할 때 해당 절을 읽는다. 역할 계약·착수·재진입·인수는 [WORKFLOW §3.2~3.5](../WORKFLOW.md#32-승인된-실행의-연속성과-게시)와 [REVIEW_PROTOCOL](../Verification/REVIEW_PROTOCOL.md)을 따른다.

## 1. 현재 배정

설계·개발·지침 결정의 root는 Astra xhigh가 기본이다. 독립 검토는 Astra xhigh가 필수다. Astra는 `gpt-6.3-astra`, Luna는 `gpt-6-luna`, Terra는 `gpt-6.1-terra`다.

첫 배정 전에 [프리셋의 적용 경로](#회사용-역할-파일)를 확인한다. 다른 프로젝트 전용인 프리셋은 사용하지 않고 [모델을 명시해 배정](#2-정책과-실제-실행의-구분)한다. 외부 검토를 포함한 활성 하위 작업은 최대 4개다. 실행 환경의 한도가 더 낮으면 그 한도를 따른다.

| 역할 | 모델·추론 | 조건·책임 |
|---|---|---|
| root | Astra xhigh 기본, 사용자의 상위 선택 유지 | 설계·Plan·배정·중요 판단·통합·기술 인수·사용자 보고 |
| explorer | Luna High | 읽기 전용 위치·관측 사실 조사 |
| researcher | Astra Low | 읽기 전용 영향·호출·재사용·대안 해석. 여러 해석이 설계 전제·검증 범위를 좌우하면 처음부터 Astra High 가능 |
| worker | Astra High | 승인 범위 구현·검증. 콜백·취소·재진입·종료·롤백이 핵심이면 root가 [§2](#2-정책과-실제-실행의-구분)에 따라 처음부터 Astra xhigh로 배정한다. |
| worker_local | Astra Medium | 파일·함수·기대 동작이 확정된 즉시 검증 가능 국소 수정 |
| tester | Astra Medium | 시험 설계·작성·실행·실패 분석. 결함을 검출할 관측 방법이나 원인 판별 절차를 설계해야 하면 root가 [§2](#2-정책과-실제-실행의-구분)에 따라 처음부터 Astra High로 배정한다. |
| reviewer | Astra xhigh 필수 | 읽기 전용 독립 설계·Plan·코드·통합·배정 문서 및 후속 검토 |
| computer_use_coordinator | Astra Medium | 화면 직접 운영·인수 및 Terra 선택 Gate 준비. 입력 반영 여부가 불분명해 원인을 판별하거나 여러 단계의 복구 순서를 설계해야 하면 root가 [§2](#2-정책과-실제-실행의-구분)에 따라 처음부터 Astra High로 배정한다. 하위 생성 금지 |
| computer_use_gate | Terra xhigh | 사용자 선택 Gate의 지정 조작·관측만 수행 |
| 사용자가 지정한 Neon 의뢰 | Gemini Neon (XHigh) | 승인된 질문과 텍스트 답변의 검수 |

난도는 해결할 질문으로 판단한다. 비동기 여부나 실행 시간·건수만으로 상향하지 않는다. 실행 중 설계 전제·검증 판정의 복잡성이 드러나면 [공통 재판단](../WORKFLOW.md#34-역할-계약과-위임)을 적용한다.

### 1.1 책임과 전달

**중요 판단.** 설계·Plan 확정, 중요 경계·구조 변경·자기 설계에 대한 중요 반론·[반복 실패 상위 판단](../Verification/REVIEW_PROTOCOL.md#same-issue-failed-attempts), 최종 기술 인수는 **Astra xhigh 이상**에서 내린다. 세션 표시·실행 근거·사용자 고지의 최신 유효 확인을 재사용한다. config·역할 이름으로 추정하지 않는다. 미확인 시 확인, 미충족 시 복귀를 요청하고 해당 판단만 보류한다. 사용자가 낮은 모델 진행을 확인하면 설계 복귀 요청을 반복하지 않으며 높은 추론을 낮추라고 요청하지 않는다. 긴급 중단·진행 보고·비의존 승인 작업은 계속한다.

**배정.** root는 질문·한정 검색과 전달 비용이 더 큰 국소 작업을 직접 처리한다. 첫 검색 결과만으로 위임하지 않는다. 넓은 조사·독립 구현과 시험·독립 리뷰는 해당 역할에 맡긴다. root의 직접 수행 범위가 worker·tester의 승인 범위를 제한하지 않는다. [공통 의뢰문과 한도](../WORKFLOW.md#34-역할-계약과-위임)를 적용한다. 외부 의뢰도 활성 작업에 포함하고 휴면 문맥과 실행 슬롯을 구분한다.

새 독립 검토자에게는 [공통 지시와 원래 요구](../Verification/REVIEW_PROTOCOL.md#review-delivery)를 함께 전달한다.

#### root에 반환하는 조건

[공통 반환 조건](../WORKFLOW.md#root에-반환하는-조건)을 적용한다. 중요 판단은 §1.1, 구형 역할이 남은 Plan은 §3을 따른다.

### 1.2 필요한 단계만 연결

#### 직접 수행과 위임

root는 요청을 받으면 먼저 범위와 의존성을 확인한다. 첫 검색 결과만으로 담당자를 늘리지 않는다. 질문의 난도, 독립적으로 인수할 수 있는 산출물, 파일과 실행 자원의 중복을 기준으로 다음과 같이 배정한다.

| 작업 조건 | 배정 |
|---|---|
| 짧은 답변, 범위가 좁은 조회, 전달보다 직접 처리하는 편이 효율적인 국소 수정 | root가 직접 처리한다. 직접 수정한 코드도 독립 리뷰를 받는다. |
| 여러 모듈의 위치·참조를 찾거나 호출 흐름과 간접 영향을 해석해야 함 | 사실 수집은 explorer, 해석·대안 분석은 researcher에게 맡긴다. 필요한 역할만 선택한다. |
| 계약과 담당 파일을 분리할 수 있는 구현 | worker에게 맡긴다. 위치·기대 동작·즉시 확인 방법이 확정된 국소 작업을 분리할 때는 worker_local을 쓴다. |
| 제품 구현과 별개로 작성할 수 있는 회귀 시험, 독립 실행·실패 분석 | tester에게 맡긴다. 제품과 시험을 나눌 수 있으면 worker와 tester를 각각 배정한다. |
| 독립 설계·계획 검토 또는 변경 후 리뷰 | [전용 reviewer](#독립-검토자-배정)를 배정한다. 작업자나 root가 자신의 결과를 독립 검토하지 않는다. |

공개 계약이 고정되어 독립 작성이 가능하면 두 담당자의 작성 경로를 나눈다. 두 파일이 준비된 뒤 tester가 통합 빌드하고 root가 최신 결과를 확인한다. 파일이나 실행 자원이 겹치면 [작업 순서](../WORKFLOW.md#역할-계약과-위임)를 조정한다.

구현 담당자는 [리뷰 요청](../Verification/REVIEW_PROTOCOL.md#독립-리뷰와-완료-보고)으로 인계한다. root의 최신 검토 결과 통지 전에는 완료를 선언하지 않는다.

### 1.3 Computer Use 기본 운영과 Terra 선택 조건

기본은 **화면 운영 담당자(`computer_use_coordinator`)의 직접 수행**이다. root는 Gate·허용 변경·동시 예산·중단 조건을 정하고 실제 모델·도구·권한을 확인한다. 입력 담당자가 조작 전에 예고한다. 화면 운영 담당자는 조작·관측·교정·정리·Gate 결과 인수를 맡는다. 최종 기술 인수는 root, 사용자 지정 인수는 사용자가 맡는다. [화면 Gate](../Verification/SCREEN_GATE.md#43-입력화면-gate의-배정과-증거)

- **Terra 선택** Gate명·대상·허용 조작/자산 변경·기준·제안 이유와 한계·대안을 알린다. 사용자가 **그 Gate에서 명시적으로 Terra를 선택**한 뒤 배정한다. 침묵·다른 Gate 승인·문서 편집은 선택 근거가 아니다.
- Terra는 지정 도구의 최소 입력 코드와 승인 시나리오의 node/pin·Undo/Redo·저장/재열기 조작·관측만 수행한다. shell·스크립트 우회, 프로그래밍 조사·설계·구현·시험 설계/작성·빌드·자동 시험·실패 분석·리뷰·개발 문서·Git·하위 생성/재개는 금지한다. 단순·읽기 전용·저비용을 근거로 다른 역할을 Terra에 맡기지 않는다.
- 예상 밖 상태·중단·한도에 닿으면 Terra는 의존 조작을 멈추고 관측·증거 위치를 반환한다. 원인 분석·복구·인수는 화면 운영 담당자가 맡는다. [화면 실패 처리](../Verification/SCREEN_GATE.md#431-화면-조작의-실패-집계와-재개)

<a id="14-computer-use-운영"></a>

### 1.4 Terra 선택 Gate의 실행과 인계

선택된 Gate에서 화면 운영 담당자가 대상·순서·예상 관측·증거·중단 조건을 고정한다. root만 해당 사용자 선택을 확인해 그 사양으로 Terra를 생성·재개·교체한다. Terra가 관측·위치·남은 상태를 반환하면 root는 원문 위치를 해석·변경 없이 전달하여 `followup_task`로 화면 운영 담당자를 재개한다. 담당자는 증거·실패·복구 범위를 확인하고 정리·인수한다. 개별 입력에 재승인을 추가하지 않는다.

화면 운영 담당자는 새 owner·Gate·사양·예산·경로가 필요하면 root에 반환한다. 화면 실패 분석은 화면 운영 담당자, 제품 교정은 worker, 시험 교정은 tester가 맡는다. 지정 담당자끼리 직접 인계하고 에디터·PIE 단일 점유·한도를 유지한다.

### 1.5 Reviewer의 어려운 쟁점 인계

[검토 결과 인수](../Verification/REVIEW_PROTOCOL.md#5-전달-형식과-결과-인수)에 따라 중요 쟁점은 reviewer가 root에 직접 반환한다. root가 자기 설계에 대한 [미해소 중요 반론](../Verification/REVIEW_PROTOCOL.md#64-root의-처리와-자기-설계-반론)을 기각하려면 [독립 설계 검토](../Verification/REVIEW_PROTOCOL.md#64-root의-처리와-자기-설계-반론)를 거친다.

### 1.6 Neon 외부 의뢰

사용자가 지정한 경우만 [승인된 범위](../../AGENTS.md#작업-범위와-진행)의 질문과 자료를 보낸다. 전송과 실행 권한을 따로 확인한다. [응답 대기](../SKILLS_AND_TOOLS.md#외부-agent-응답-대기) 후 모델·대화 식별자·실제 응답 범위를 원래 의뢰와 대조한다. 해당 답변이 필수 독립 검토를 대체하지 않는다.

## 2. 정책과 실제 실행의 구분

### 회사용 역할 파일

이 PC에서는 `$env:CODEX_HOME`이 회사용 `.codex-company` 홈인지 확인한다. 이 홈의 `agents`에서 아래 역할 이름과 같은 TOML의 `model`, `model_reasoning_effort`, `developer_instructions`를 읽는다. 역할 이름만 일치해도 지시가 다른 프로젝트 경로 전용이면 현재 저장소에 적용할 수 없다. 그 프리셋을 호출하거나 다른 프로필 설정을 가져오지 않는다.

| 담당 | Codex 역할 이름 |
|---|---|
| explorer | `uear_explorer` |
| researcher | `uear_researcher` |
| worker | `uear_worker` |
| worker_local | `uear_worker_local` |
| tester | `uear_tester` |
| reviewer | `uear_reviewer` |
| computer_use_coordinator | `uear_computer_use_coordinator` |
| computer_use_gate | `uear_computer_use_gate` |

1. 첫 배정·관련 변경 때 모델·추론·권한·역할 지시를 도구와 대조한다. 유효한 확인은 재사용하고 맞는 전용 프리셋을 쓴다.
2. 프리셋의 대상 경로가 다르거나 역할 선택을 지원하지 않거나 모델 고정값이 맞지 않으면 도구가 지원하는 조합에 한해 `default`와 `fork_turns="none"`, `model`, `reasoning_effort`를 명시하고 아래 역할 계약과 현재 작업의 허용 경로·권한을 전달한다.
3. 예외 배정의 실제 모델·추론을 실행 기록에서 확인한다. 불일치 시 의존 판단을 보류하고 담당자를 교체한다. 교체 시 원래 실패·시도 횟수, 남은 시간·실행 한도와 근거·범위·점유를 인계한다.

활성 담당자에게는 `send_message`로 전달하고 휴면 담당자는 `followup_task`로 재개한다. 재개는 모델·추론·권한을 유지한다. 파일 편집은 현재 세션을 재설정하지 않는다.

읽기 전용 작업 계약은 파일·Git 수정 금지다. 실제 쓰기 차단은 sandbox를 확인한다. 맞는 read-only 프리셋을 우선한다. workspace-write를 물려받은 일반 역할도 독립 문맥·필요 모델·명시적 수정 금지·읽기 접근을 갖추면 검토할 수 있다. 쓰기 차단을 가장하거나 권한을 넓히지 않는다. 기술적 격리가 사용자 필수 Gate이거나 읽기 자체가 막히면 root에 반환한다.

### 대체 배정의 역할 계약

root가 회사용 역할에 대응하는 책임과 금지 사항을 새 문맥에 전달한다. 예를 들어 독립 검토는 `agent_type="default"`, `fork_turns="none"`, `model="gpt-6.3-astra"`, `reasoning_effort="xhigh"`를 지정한다. worker와 tester도 별도 문맥에 [배정표](#1-현재-배정)의 모델과 추론 수준을 각각 명시한다. 역할별 의뢰에는 다음 공통 조건과 해당 역할의 조건을 넣는다.

- 모든 담당자는 현재 작업 루트와 허용 파일만 다룬다. 타인 변경을 보존하고 추가 위임·외부 의뢰·커밋·게시를 하지 않는다. 역할·범위·권한이 맞지 않으면 근거를 root에 보낸다.
- explorer는 위치와 관측 사실, researcher는 호출 관계·재사용·영향과 반례를 읽기 전용으로 조사한다.
- worker는 설계·계획 인수나 비대상 근거를 확인한 뒤 지정한 제품 파일만 수정한다. worker_local은 기존 계약 안의 국소 변경만 처리한다. 전제가 바뀌면 해당 구현을 멈추고 root에 보낸다.
- tester는 지정 시험 파일만 작성하고 실행 환경, 최초 실패, 선택·통과·실패·건너뜀 건수를 전달한다. 제품 결함은 worker에게 인계해 재검증한다. 통과를 위해 기대값을 바꾸지 않는다.
- 코드를 작성한 모든 담당자는 대상 판본과 관측·미검증 사항을 리뷰 요청으로 전달한다. 최신본의 독립 리뷰와 필수 지적 해소를 root가 확인해 알릴 때까지 완료를 선언하지 않는다.
- reviewer에게는 [검토 지시](../Verification/REVIEW_PROTOCOL.md#review-delivery)를 전달한다. 화면 담당자에게는 [역할별 조작 경계](#13-computer-use-기본-운영과-terra-선택-조건)와 [입력 한도](../Verification/SCREEN_GATE.md)를 전달한다.

### 독립 검토자 배정

1. root가 [검토 단계](../Verification/REVIEW_PROTOCOL.md#독립-검토-선택)와 대상을 정한다. 설계·조정·구현에 참여하지 않은 검토자에게 원래 요구, 대상 버전, 검토 질문, 근거와 미확인 사항을 전달한다. 검토자에게 파일·Git 변경과 추가 위임을 금지한다.
2. 적용 경로와 모델이 일치할 때만 별도 문맥의 `uear_reviewer`를 쓴다. 프리셋을 쓸 수 없으면 [대체 배정의 역할 계약](#대체-배정의-역할-계약)을 전달하고 `agent_type="default"`, `fork_turns="none"`, `model="gpt-6.3-astra"`, `reasoning_effort="xhigh"`를 명시한다. 부모의 설정을 상속하거나 역할 이름만으로 판정하지 않는다. 읽기 전용 권한을 우선하고, 지시로만 수정을 금지한 경우에는 실제 권한과 구분한다.
3. root는 검토자 실행 기록에서 실제 모델·추론 수준과 검토 대상을 대조한다. 후속 검토는 독립성을 유지한 같은 검토자를 재개할 수 있다. 검토자 식별 정보와 확인 결과를 해당 작업에 남긴다.
4. 배정 불가, 미확인, 불일치 또는 검토 중단 시 해당 검토는 미충족이다. 자체 점검이나 다른 모델의 의견으로 대체하지 않는다. 올바른 검토자를 배정할 수 있을 때까지 영향받는 착수·인수만 보류하고 독립 작업은 계속한다.

## 3. 과거 결정과 실행 기록

`architect`는 root의 설계·중요 판단·인수, `executor`·`총괄`은 root의 배정·순서·자원·통합으로 읽는다. `reviewer → advisor → architect`는 `reviewer → root`로 잇는다. 원래 회차·한도·권한·Gate를 유지하며 역할 이관만으로 기능 문서나 사용자 파일을 수정하지 않는다.

## 4. Codex 실행 환경

- **Case.** [사례 목록](../Cases/README.md)에서 조건·관측·교정 방법을 직접 대조한다.
- **긴 실행.** `exec_command`의 `session_id`는 `write_stdin`, `functions.exec`의 `cell_id`는 `functions.wait`로 기다린다. 담당자·채팅은 `wait_agent`·`wait_threads` 등 해당 도구로 기다린다. [공통 대기·출력](../SKILLS_AND_TOOLS.md#67-긴-실행과-결과-대기)
- **사용량.** [기록 조건](../TASK_RECORDS_AND_HANDOFFS.md#52-사용량-기록)을 따른다.

### pstack 선택 범위

[기법 선택](../SKILLS_AND_TOOLS.md#pstack-원본-선택) 시 `setup-pstack`, `poteto-mode`, `automate-me`, `make-bot-ui`, `recall`, `show-me-your-work`, `swarm`은 자동 선택·연쇄 실행에서 제외한다. 설치·노출 설정은 유지한다.

배정과 기록은 [작업 의뢰·결과](../TASK_RECORDS_AND_HANDOFFS.md#53-에이전트-간-의뢰와-결과)를 따른다. `poteto-mode/playbooks/`의 `eval.md`와 `trace-forensics.md`는 필요할 때 개별 참고한다.
