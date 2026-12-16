# DirectX 01 · 정점 세 개로 그리는 첫 삼각형

[영상으로 따라 하기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX01) · [영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0) · [실습 목록](../../README.md)

**그리기 명령의 숫자 하나를 바꾸면 왜 삼각형이 사라질까요?** C++로 정점의 위치를 정하고 HLSL 픽셀 셰이더에서 색을 지정한 뒤, Direct3D 11에 그리기 명령을 보냅니다.

| [시작 코드](Start/main.cpp) | [완성 코드](Solution/main.cpp) | [도전 과제 풀이](Challenge/main.cpp) |
|---|---|---|
| ![남색 배경](Reference/Start.png) | ![파란 삼각형](Reference/Solution.png) | ![윗점이 오른쪽으로 이동한 삼각형](Reference/Challenge.png) |

## 프로젝트 열기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상을 준비하세요. 저장소 전체를 내려받고 `DirectX/01-Triangle` 폴더에서 PowerShell을 엽니다.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp)를 고치세요. 저장 후 마지막 두 명령을 다시 실행합니다. 영상처럼 창 대신 픽셀을 저장하려면 실행 명령 끝에 `--capture frame.ppm`을 붙이세요. 같은 이름의 파일이 있으면 덮어씁니다.

## 1. 정점 배치

처음에 짙은 남색 창만 보이면 정상입니다. `positions`의 세 줄을 다음 좌표로 바꿔 보세요. 첫 값은 x, 다음 값은 y입니다. 이 실습에서 (0, 0)은 화면 가운데이며 오른쪽과 위로 갈수록 각 값이 커집니다.

~~~cpp
const float positions[] = {
    -0.65f, -0.50f,
     0.65f, -0.50f,
     0.00f,  0.65f
};
~~~

`lab::triangle`이 이 배열을 GPU로 보내고 두 셰이더를 준비합니다. 아직 아래의 그리기 명령은 주석 처리돼 있습니다.

## 2. 그리기

`context->Draw` 앞의 `//`를 지웁니다.

~~~cpp
context->Draw(3, 0);
~~~

첫 인수 3은 읽을 정점의 수, 다음 인수 0은 읽기를 시작할 정점 번호입니다. 공통 코드가 설정한 삼각형 목록 모드에서는 정점 세 개가 삼각형 하나를 이룹니다.

## 3. 색 실험과 오류 재현

1. HLSL 문자열 안의 `float4(0.08, 0.65, 1.0, 1.0)`을 `float4(1.0, 0.4, 0.08, 1.0)`으로 바꿉니다. 빨강·초록·파랑·알파 순서입니다. 저장하고 빌드한 뒤 주황색으로 바뀌었는지 확인하세요.
2. `Draw(2, 0)`으로 실행합니다. 삼각형을 완성할 세 번째 정점이 없으므로 아무것도 그려지지 않습니다. 선분으로 자동 전환되지도 않습니다.
3. `Draw(3, 0)`과 원래 색을 복구하세요.

## 도전 과제

밑변 양 끝은 그대로 두고 윗점만 오른쪽으로 옮겨 보세요.

<details><summary>힌트와 검산</summary>

다섯 번째 숫자인 세 번째 정점의 x를 `0.35f`로 바꿉니다. 밑변의 길이와 높이를 유지했으므로 좌표 공간에서의 넓이는 두 경우 모두 1.30 × 1.15 ÷ 2 = 0.7475입니다.

</details>

## 결과 확인

남색만 보인다면 좌표 세 쌍과 `Draw`의 주석, 첫 인수가 3인지 확인하세요. HLSL 컴파일 오류는 터미널에서 `ps_5_0` 앞에 표시된 메시지로 추적합니다.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

위 검사는 `Solution`과 `Challenge`를 각각 960 × 540으로 렌더링해 주요 픽셀 값을 확인합니다. 수정 중인 `Start`는 위의 기준 이미지와 직접 비교하세요.

[공통 코드](../Common/lab.cpp)는 Direct3D 11 장치, 렌더 타깃, 윈도우와 캡처를 준비합니다. 하드웨어 장치를 생성하지 못하면 Windows의 소프트웨어 렌더러 WARP로 전환합니다. 실행할 때 `--warp`를 붙여 직접 선택할 수도 있습니다.

[이론 01 · 프리미티브](https://hcds-optix-lab.aister.chatgpt.site/courses.html#01) · [다음 실습 · 정점 색](../02-VertexColor/)
