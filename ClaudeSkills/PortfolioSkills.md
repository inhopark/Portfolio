# PortfolioSkills

이력서·포트폴리오 PDF 작업 규칙.

## 1. 대상

- 1.1 저장소 루트의 포트폴리오_Unreal_박인호.pdf, 포트폴리오_Unity_박인호.pdf
- 1.2 비공개 저장소 `https://github.com/inhopark/Resume`의 자기소개서_박인호.pdf, 경력기술서_박인호.pdf. 공개 저장소엔 커밋하지 않는다.
- 1.3 모두 HTML을 헤드리스 Chrome으로 인쇄한 PDF다. 원본 HTML이 없으면 레플리카를 만들어 렌더링하고, 문장만 바꿀 땐 PDF를 직접 고친다(2.6).

## 2. 작업 절차

- 2.1 고친 내용은 먼저 `<원본명>_draft.txt`(한 줄 한글 약 35자)로 보여주고, 확정되면 원본 이름으로 PDF를 만든다. `_draft` PDF는 만들지 않고, `_draft.txt`는 요청 전엔 커밋하지 않는다.
- 2.2 렌더링 경로는 `file:///C:/...` 형식. PDF가 안 바뀌면 캐시 문제라 `--user-data-dir`, `--disk-cache-dir`에 매번 새 임시 경로를 주고 끝나면 지운다.

```
"C:\Program Files\Google\Chrome\Application\chrome.exe" --headless=new --disable-gpu --no-pdf-header-footer --print-to-pdf="<출력>.pdf" "file:///<html 절대경로>"
```

- 2.3 페이지 나눔 CSS는 최소로 건다. 제목류(`.tag`, `.project-title`, `.sub-title`, `.company-row`, `h3`)엔 `break-after: avoid`, `break-inside: avoid`는 작은 단위(`ul.bullets li`, `.info-card`)에만. 큰 컨테이너엔 걸지 않는다.
- 2.4 섹션 시작 페이지를 지정받으면 그 제목에만 `.page-start { break-before: page; }`를 걸고 목차의 `p.N`을 확인한다. 안 들어가면 임의로 줄이지 말고 옵션(페이지 추가 / 섹션 분할 / 구간 전용 클래스로 폰트 축소 / 내용 축약)을 제시한다.
- 2.5 포트폴리오 Unreal / Unity 중 하나를 고치면 다른 쪽도 같은 순서·내용으로 맞추고, 엔진별 차이만 둔다.
- 2.6 HTML 없이 문장만 바꿀 땐 PyMuPDF로 고친다.
  - 기존 줄은 redact(`fill=False`)로 지우고, 같은 origin에 원래 폰트·크기·색으로 넣는다. 한글 폰트는 `C:/Windows/Fonts/malgun.ttf`.
  - 저장 전 `subset_fonts()`로 줄이고, 수정 전과 용량을 비교한다.
  - 임시 폴더에서 만들고 해당 페이지를 PNG로 확인한 뒤 덮어쓴다. 줄 수가 늘어 카드를 넘치면 먼저 확인한다.
- 2.7 팁·목록은 번호를 붙이고 항목마다 한 줄로 쓴다.
- 2.8 자기소개서는 맨 위에 한 줄 제목, 주제별 문단마다 소제목을 둔다. 문장이 주제에 맞는지 확인하고, 분량은 전체 글자 수만 맞춘다.

## 3. 디자인

- 3.1 이력서·경력기술서·자기소개서는 원본 톤을 따른다. 어두운 타이틀, 초록(`#16794f` 계열) 포인트, 초록 사각 숫자 배지, 옅은 초록 정보 카드, 초록 필 소제목 태그, `▸` 불릿.
- 3.2 폰트 크기는 경력기술서_박인호.pdf(2026-09 개정판) 기준. 벗어나려면 먼저 확인한다.

| 요소 | 크기 / 굵기 |
|---|---|
| 본문 | 10pt, `line-height: 1.55` |
| `h1` | 22pt, 800 |
| `h2` | 13pt |
| `.badge` | 10pt, 700 |
| `.proj-title` | 10.5pt, 700 |
| `.proj-meta` | 8.5pt, 연회색 |
| `.subtag` | 8.3pt, 700 |
| `.tag` | 7.8pt, 600 |
| `ul.bullets li` | 9pt |

- 3.3 포트폴리오_Unreal_박인호.pdf는 다크 테마 16:9 슬라이드(960 × 540pt, `@page { size: 1280px 720px; margin: 0; }`, 1장 = 1페이지). 원본 HTML이 없어 슬라이드 추가·레이아웃 변경 땐 전체를 다시 만든다.
  - 배경 `#0a0d13` + 오른쪽 위 옅은 radial gradient, 포인트 민트 `#2ee6a6`, 보조로 파랑 / 노랑 / 회색 / 빨강 상단 띠 카드
  - 폰트는 본문 맑은 고딕, 코드·터미널 Consolas
  - 구성: 자간 넓은 영문 라벨 → 흰색 굵은 제목 → 아이콘 목록 / 카드 그리드 / 초록 선 인용 박스 / 터미널 박스
  - 마지막은 THANK YOU 페이지, 새 슬라이드는 그 앞에 넣는다.
  - 다른 엔진으로 오해될 용어(unity build의 unity 등)는 풀어 쓴다.
