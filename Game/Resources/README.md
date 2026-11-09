# LAST ZONE 제출 리소스

프로젝트 파일에 등록한 아래 9개 파일을 빌드할 때 실행 파일 옆 `Resources`에 같은 구조로 복사한다. 실행 파일을 이동할 때는 `Resources`와 빌드에 포함된 DLL도 함께 옮긴다.

| 파일 | 게임 내 사용 | 제작 |
|---|---|---|
| `Images/LastZone/arena_v1.png` | 1280 × 720 경기장 배경 | 이미지 생성 |
| `Images/LastZone/characters_walk_v1.png` | 플레이어와 좀비 3종의 걷기·대기 | 이미지 생성 |
| `Images/LastZone/combat_effects_v1.png` | 총구 섬광, 탄착, 적 소멸 | 이미지 생성 |
| `Images/LastZone/hud_icons_v1.png` | 체력, 총알, 조준점 | 이미지 생성 |
| `Sounds/bgm.wav` | 반복 배경음악 | 직접 합성 PCM WAV |
| `Sounds/start.wav` | 시작·재시작 | 직접 합성 PCM WAV |
| `Sounds/shot.wav` | 사격 | 직접 합성 PCM WAV |
| `Sounds/hit.wav` | 플레이어 피해 | 직접 합성 PCM WAV |
| `Sounds/wave.wav` | 웨이브 완료·최종 승리 | 직접 합성 PCM WAV |

캐릭터 프레임은 인접 행이 섞이지 않도록 실제 여백에 맞춰 자른다. HUD는 아이콘별 영역을 사용한다. 전투 효과의 등장 연출 행과 HUD 아랫줄의 아이콘 4개는 시트에 포함된 예비 소재다. 원본 이미지와 사운드의 제작 기록은 [배경·캐릭터](Images/LastZone/README.md), [전투 효과·HUD](Images/LastZone/추가리소스안내.md), [사운드](Sounds/README.md)에 있다.
