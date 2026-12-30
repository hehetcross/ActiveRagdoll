# Windows Job의 무결성 수준과 편입 권한

**기존 관측** Windows 11의 동일 사용자·세션에서 일반 런처와 상승 관찰자로 확인했다.

**조회 단서** `reader_cannot_assign_and_query`, `guest_job_access_contrast_unconfirmed`, `OpenJobObjectW`, `JOB_OBJECT_ASSIGN_PROCESS`.

## 확인 방법

생성한 Job의 실제 무결성 라벨과 DACL을 함께 확인한다. 일반 토큰으로 조회·편입·두 권한의 조합·설정·종료 각각의 핸들 유효성과 Win32 오류를 기록한다. 허용할 편입과 금지할 제어를 실제 자식 수명까지 검증한다.

## 관측과 적용 범위

기존 Job 시험에서 같은 사용자에게 DACL로 조회와 편입을 허용해도 일반 런처가 두 권한으로 Job을 열지 못했다. 최초 실패에는 무효 핸들만 남았다. 후속 대조에서는 상승 관찰자가 서로 다른 이름으로 만든 두 전용 Job의 소유자, DACL 지문과 NoWriteUp 정책이 일치했다.

| 일반 런처가 요청한 권한 | 기본 생성 후 높은 무결성으로 관측 | 중간 무결성을 명시해 생성 |
|---|---|---|
| 조회 | 허용 | 허용 |
| 편입 또는 조회와 편입 함께 | 오류 5 | 허용 |
| 설정 또는 종료 | 오류 5 | 오류 5 |

일반 런처가 직접 생성한 자식은 시작 시점부터 교정한 외부 Job과 내부 Job에 함께 속했다. 상승 관찰자가 외부 Job을 마감한 후 새 생성은 오류 1816으로 거절됐고 대조 자식은 정상 종료했다. 일반 런처가 편입해야 하는 새 전용 Job에만 이 선택을 적용했다. 기존 ACL이나 시스템 정책은 변경하지 않았다.

[Windows 무결성 검사](https://learn.microsoft.com/en-us/windows/win32/secauthz/mandatory-integrity-control)와 [Job 접근 권한](https://learn.microsoft.com/en-us/windows/win32/procthread/job-object-security-and-access-rights)을 함께 대조한다. 다른 계정·세션이나 다른 커널 개체에 같은 조건이 성립하는지는 별도로 확인한다.

이전 환경의 관측이다. 현재 환경에서는 같은 조건의 대조 결과를 확인한 뒤 적용한다.
