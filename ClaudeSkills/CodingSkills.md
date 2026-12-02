# CodingSkills

코드 스타일 규칙. 없는 부분은 언어 표준(C++: Unreal Engine Coding Standard, C#: Microsoft C# 코딩 규칙)과 주변 코드를 따르고, 겹치면 이 파일이 우선이다.

## 1. 객체지향 설계

- 1.1 설계는 항상 객체지향으로 먼저 생각한다. 다른 모든 규칙보다 우선한다.
- 1.2 객체지향 특성
  - 캡슐화: 데이터와 그걸 바꾸는 로직을 한 클래스에 두고, 외부엔 읽기만 공개한다. (C#은 `{ get; private set; }`)
  - 추상화: 공통 개념은 부모·인터페이스로 뽑고, 구현은 숨긴다.
  - 상속: 공통 흐름은 부모에 두고, 자식은 달라지는 부분만 채운다.
  - 다형성: 호출부는 부모 타입으로 다루고, 동작은 자식이 정한다.

## 2. 클래스 구조

- 2.1 멤버 순서: 중첩 타입 → enum → 상수 → 필드 → 생명주기 메서드 → 기능별 메서드 → private 헬퍼
- 2.2 생명주기 메서드는 호출 순서대로 둔다. (`Initialize` → `OnReady` → `OnStart` → `OnProgress` → `OnCompleted` → `Success` / `Fail` → `FinalizeResult`)
- 2.3 메서드는 기능별로 묶고, 그 안에서 접근 제한자 → 종류 순. 한 기능 전용 조회 함수도 그 묶음에 둔다.
- 2.4 상태 변경은 한 함수(`SetXxxState`)에서만 하고, 성공 여부를 bool로 반환한다.
- 2.5 부모는 자식이 채울 `protected virtual` 빈 함수를 두고, `override`는 부모 함수를 먼저 호출한다.
- 2.6 동작 방식은 enum 필드로 정한다. 종류별 객체 생성은 enum → 생성 함수 매핑에 등록하고, 중복 등록은 막는다.

## 3. 주석

- 3.1 주석은 넣지 않고, 기존 주석은 고치지 않는다. 이름 변경으로 주석이 틀려지면 확인받고 고친다.
- 3.2 클래스 끝 표시: C++는 헤더 클래스 선언 끝에 `};// end class`(클래스 없는 헤더·`.cpp` 제외), C#은 `}// end class`.

## 4. 네이밍

- 4.1 약어 없이 쓴다. (`PC` → `PlayerController`)
- 4.2 bool은 참·거짓이 드러나게 짓는다. (C++ `bIsEnabled`, C# 필드 `_isPaused`)
- 4.3 새 enum은 `E`를 붙인다. `E` 없는 기존 enum은 요청 전엔 안 바꾼다.
- 4.4 메서드 이름 패턴
  - `OnXxx` 상태 전환, `OnXxxCompleted` 비동기 완료 콜백
  - `SetXxx` / `GetXxx` 값, `IsXxx` / `ContainsXxx` bool 조회
  - `CheckXxx` 조건 확인 후 처리, 처리 여부를 bool로 반환
  - `LoadXxxUI` / `ShowXxx` / `CloseXxxUI` UI 열기 / 표시 / 닫기
  - `RegisterXxx` / `AddXxx` / `RemoveXxx` / `ClearXxx` 등록 / 추가 / 제거 / 초기화
  - `StartXxx` / `StopXxx` / `PauseXxx` / `ResumeXxx` 동작 제어
  - `Xxx_Success` / `Xxx_Failure` 성공 / 실패 분기, Xxx_상황 상황별 분리 (`ApplyClearState_Login`)

## 5. 서식

- 5.1 중괄호는 항상 새 줄(Allman). 한 줄짜리 `if` / `for`도 `{ }`로 감싼다. C++ 한 줄 `FORCEINLINE` getter만 예외.
- 5.2 `if(`, `else if(`, `for(`는 괄호 앞 공백 없음. `foreach (`, `switch (`는 있음.
- 5.3 관련 필드끼리 묶고 묶음 사이에 빈 줄 하나. `#region`은 쓰지 않는다.

## 6. 분기와 반복

- 6.1 enum 분기는 `if` / `else if` 체인이 기본. `switch`는 아래 형식(C++·C# 공통).

```cpp
switch (State)
{
    case EState::Idle:
        {
            ...
        }
        break;
}
```

- 6.2 진입 조건은 앞에서 바로 `return`한다. 여러 객체를 차례로 초기화할 땐 null이 아닐 때 `if` 안에서 처리한다.
- 6.3 삼항 연산자는 단순 값 대입에만 쓴다.
- 6.4 bool은 항상 `== true` / `== false`로 비교한다. `!`는 쓰지 않는다.
- 6.5 할 수도 안 할 수도 있는 처리는 bool을 반환하고, 호출부는 `== false`일 때 대체 처리한다.
- 6.6 인덱스 `for`는 `++i` / `--i`. 순회 중 삭제는 역순으로 돈다.

## 7. 변수와 타입

- 7.1 타입을 명시한다. (`auto`, `var`, 대상 타입 `new()` 금지)
- 7.2 접근 제한자는 `private`까지 명시한다.
- 7.3 필드는 선언 시 초기값을 명시한다. C++는 포인터·숫자·bool·enum만 (`TArray`, `TWeakObjectPtr`, `FTimerHandle` 등 생략).
- 7.4 null은 명시적으로 비교한다(`!= nullptr`, `!= null`). C++는 조건문 안에서 선언하지 않는다. C# `?.`는 델리게이트 호출에만 쓴다.
- 7.5 함수 인자에 다른 함수 호출 결과를 바로 넣지 않고, 변수에 담아 넘긴다.

## 8. 로그

- 8.1 형식: `## 시스템명 ## 함수명 또는 상황 ## 키 : 값`
- 8.2 경고성 로그는 메시지에 `Warning` / `Error`를 넣는다. 진행 불가 실패(데이터 없음, 생성 실패, 중복 등록)는 에러 로그로 남긴다.
- 8.3 상태·설정값을 바꾸는 함수는 바뀐 값을 로그로 남긴다.
- 8.4 C++는 `UE_LOG`, 진행 불가 실패는 `Error` verbosity. enum은 `*UEnum::GetValueAsString(Value)`, bool은 `*LexToString(bValue)`.
