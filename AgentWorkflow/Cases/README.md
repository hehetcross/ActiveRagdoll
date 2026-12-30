# 검증 사례

## 사례 찾기

```shell
rg --no-heading --glob '!README.md' '^# ' AgentWorkflow/Cases
```

작업 시작·재실행·인계 또는 예상 밖의 결과가 나왔을 때 관련 조건을 직접 대조한다. 아래 사례는 판별 방법을 설명한다. 별도 관측이 없으면 현재 프로젝트에서 같은 실패가 발생했다고 판단하지 않는다.

- [검증 범위가 요청보다 커질 때](auxiliary-gate-scope-expansion.md)
- [자산 변경 전 복구 가능성](candidate-recovery-bytes.md)
- [비동기 시험 정리](deferred-fixture-restoration.md)
- [시험 자산의 영구 저장](fixture-persistence-contract-migration.md)
- [렌더링 전제 확인](graphics-test-preflight.md)
- [이전 시험 출력 혼입](ignored-fixture-output-reuse.md)
- [물리 제어권 중복](lease-overlap-before-final-snapshot.md)
- [재현 자료 인계](local-preservation-without-handoff.md)
- [네이티브 오류 조사](native-error-observation-layer-switch.md)
- [패키지 자산 식별](packed-resource-identity.md)
- [주요 결과가 막힌 경우](primary-result-blocked-followup-choice.md)
- [고정한 전제 재검토](reassessment-frozen-assumption.md)
- [비동기 종료 확인](returned-channels-and-async-shutdown.md)
- [부모 액터 종료와 지연 반환](component-release-order.md)
- [검토 기준 전달](standard-not-delivered-to-delegates.md)
- [델리게이트 관측 누락](subscriber-assertion-caught-by-dispatch.md)
- [시험 입력의 실제 사용](test-fixture-consumer-reachability.md)
- [에디터 프로세스 종료](editor-process-exit.md)
- [에디터 입력 초점](pie-input-focus.md)
- [직렬화 호환성](asset-serialization.md)
- [자동화 시험 필터](automation-test-filter.md)
- [성능 측정 구간](usage-cycle-attribution-window.md)
- [Windows 디렉터리 핸들을 열었는데도 이름을 바꿀 수 있었던 사례](windows-directory-share-delete.md)
- [Windows ETW 세션의 기록 스레드와 이름 재사용](windows-etw-session-identity.md)
- [Windows Job의 무결성 수준과 편입 권한](windows-job-integrity-and-assignment.md)
- [Neon 응답 대기와 취소](neon-print-timeout.md)
- [Neon 요청 범위 누락](neon-review-request-boundary.md)

## 등록과 소유권

원인과 같은 사건의 교정 효과를 확인했고 다른 작업에서도 같은 적용 조건이 생길 교훈을 등록한다. 같은 전제에서 나온 여러 실패는 한 사건이다. 조건과 교정 행동이 같으면 기존 Case에 원본 근거를 연결한다. 최초 결과와 미해결 사건·유효 RED·일회성 오류는 해당 Task에 둔다. 제품 결함은 코드·회귀 시험에서 교정한다. [최초 관측과 등록 검토](../Verification/VERIFICATION_AND_RECOVERY.md#최초-관측과-case-등록)

판별 가능한 조건은 먼저 기존 도구·타입·실행 경로에서 예방할 수 있는지 확인한다. 판단이 필요한 교훈은 해당 정본과 연결한다.

등록 권한·통지·승인은 에이전트별 배정 문서를 따른다. 별도 등록 조건이 없다면 신규 Case는 사용자 승인 뒤 추가한다. 기존 Case는 승인된 수정 범위에서 갱신하며 읽기 전용 담당자는 기존 인수 경로로 후보와 근거를 반환한다. 기록 권한은 도구·제품 변경과 게시 권한을 확대하지 않는다. [Codex](../ModelRouting/MODEL_ROUTING_Codex.md#4-codex-실행-환경)

## 사례 파일

설명용 예시는 문제의 적용 조건과 확인 방법을 기록한다. 실제로 관측한 사건을 등록할 때는 제목·상태·조회 단서·적용 조건·교정 행동과 원본 근거를 남긴다. 기존 검사가 문제를 예방하거나 다른 사례로 대체한 경우에는 그 근거도 연결한다. 원본은 해당 Task·실행 결과·소스에 연결한다. 조회 단서는 실제 입력에 들어오는 경로·도구/명령·오류 구문 중 하나 이상을 쓴다.

## 수명과 정리

조회만으로 갱신하지 않는다. 나이·조회 빈도·파일 수·분량만으로 유효한 적용 조건·대표 사례·원본 근거를 제거하지 않는다. 새로운 근거, 확인된 적용 조건 오류·무효화·흡수·대체를 반영한다.

[기존 진입점에서 정상·위반·허용 예외를 판별](../SKILLS_AND_TOOLS.md#63-자동-검사의-도입-기준)한 범위만 흡수로 인정한다. 부분 흡수는 남은 조건·판단 책임·조회 단서를 유지한다. 흡수를 근거로 상시 검색에서 제외하려면 모든 적용 조건을 검증한다. 축약할 때는 제목·상태·목적·적용 범위와 흡수 근거를 남긴다. 대체·철회와 축약은 이전 기록·단서·사건 근거로 이어지는 링크를 유지한다.
