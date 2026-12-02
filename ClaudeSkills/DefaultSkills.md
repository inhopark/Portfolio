# DefaultSkills

프로젝트와 관계없이 따르는 기본 작업 규칙.

## 1. 규칙 파일

- 1.1 `CLAUDE.md`와 Skills 파일은 바꿀 문구를 먼저 보여주고 승인받은 뒤 고친다. 규칙을 추가할 땐 모든 Skills 파일에서 비슷한 규칙을 먼저 확인한다.
- 1.2 규칙으로 만들 만한 요청·지적이 보이면 결과 보고 때 넣을 파일과 문구를 제안한다.
- 1.3 번호는 섹션 `## N. 제목`, 규칙 `N.M`, 하위 항목은 번호 없음. 새 규칙은 섹션 끝에 붙이고, 번호가 바뀌면 참조도 고친다. 다른 파일 규칙은 `CodingSkills 7.4`처럼 가리킨다.

## 2. 파일 수정

- 2.1 인코딩(BOM 유무)과 줄바꿈(CRLF / LF)을 유지한다.
- 2.2 마크다운에서 한글은 백틱으로 감싸지 않는다. 코드 블록은 예외.

## 3. git

- 3.1 커밋·푸시는 요청할 때만 한다. "커밋해줘"는 푸시까지 포함한다.
- 3.2 빌드 산출물과 생성 파일(`.sln`, `.vcxproj`, `Binaries/`, `Intermediate/`)은 커밋하지 않는다.
- 3.3 C++ / C# 변경은 커밋 전에 자동 테스트(4.4 / 5.2)를 돌려 로그로 검증한다. 성공하면 커밋하고, 실패하면 커밋하지 않고 보고한다. 로그만 봤으면 화면은 확인 안 했다고 보고한다.

## 4. 언리얼

- 4.1 C++ 수정 후 에디터 타겟을 빌드한다. 여러 파일이나 include를 바꿨으면 `-DisableUnity` 빌드도 통과시킨다.
- 4.2 엔진 경로는 `.uproject`의 `EngineAssociation`으로 `%ProgramData%\Epic\UnrealEngineLauncher\LauncherInstalled.dat`의 `InstallLocation`을 찾는다.
- 4.3 `Source/` 파일 추가·삭제·이동, `.Build.cs` / `.Target.cs` 수정, `.uproject` 모듈·플러그인 수정 시 빌드 전에 프로젝트 파일을 재생성하고 `Result: Succeeded`를 확인한다. `UnrealBuildTool.exe`는 직접 실행하지 않는다.
- 4.4 자동 테스트 명령은 `ToggleAutoCycleMode`.
- 4.5 BP에 노출된 `UPROPERTY` / `UFUNCTION` 이름은 바꾸지 않는다. `UENUM` 값 추가·순서 변경 전엔 `Content/`에서 참조를 검색한다.

```
빌드:    "<엔진>\Engine\Build\BatchFiles\Build.bat" <프로젝트>Editor Win64 Development -Project="<.uproject>" -WaitMutex
재생성:  "<엔진>\Engine\Build\BatchFiles\Build.bat" -projectfiles -project="<.uproject>" -game -engine -progress
테스트:  "<엔진>\Engine\Binaries\Win64\UnrealEditor.exe" "<.uproject>" -game -windowed -ResX=960 -ResY=540 -nosound -unattended -ExecCmds="ToggleAutoCycleMode" -abslog="<로그>"
```

## 5. 유니티

- 5.1 C# 수정 후 컴파일 오류만 확인한다. 플레이 모드 테스트는 요청할 때만 한다.
- 5.2 자동 테스트는 플레이어를 스크래치 폴더에 빌드해 `-autoCycle`로 실행하고, 로그와 종료 코드(0 = 성공)로 검증한다. 빌드 중 다시 저장된 `ProjectSettings/`, `Assets/Settings/`는 되돌린다.

```
빌드:    "<Unity>\Editor\Unity.exe" -batchmode -quit -projectPath "<프로젝트>" -buildTarget Win64 -buildWindows64Player "<출력>\MissionSystem.exe" -logFile "<빌드 로그>"
테스트:  "<출력>\MissionSystem.exe" -autoCycle -screen-fullscreen 0 -screen-width 960 -screen-height 540 -logFile "<실행 로그>"
```

## 6. 마무리

- 6.1 작업이 끝나면 요청대로 됐는지, 빠진 것, 틀린 것, 다른 곳 영향, 더 나은 방법을 다시 검토한 뒤 보고한다.
