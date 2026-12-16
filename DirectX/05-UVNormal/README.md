# DirectX 05 · UV와 법선을 색으로 읽기

[실습 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05) · [1080p 영상과 한글 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [같은 실험을 GLSL로 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05) · [전체 실습](../../README.md)

**어느 방향으로 무늬가 뒤집혔을까요?** 텍스처를 붙이기 전에 좌표 자체를 색으로 바꿉니다. 04강 방의 위치와 카메라는 그대로 두고, 셰이더의 출력만 바꾸며 결과를 읽어 보세요.

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![기존 방](Reference/Start.png) | ![빨강과 초록으로 표시한 UV](Reference/Solution.png) | ![V축 반전](Reference/Bug.png) | ![월드 공간의 법선 방향](Reference/Challenge.png) |

## 시작하기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상이 필요합니다. 저장소 전체를 내려받고 `DirectX/05-UVNormal`에서 PowerShell을 여세요.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp) 안의 HLSL 문자열을 수정합니다. 저장한 뒤 마지막 두 명령을 반복하세요. [공통 코드](../ShaderCommon/room.cpp)는 입력 구조체와 상수 버퍼 선언을 문자열 앞에 붙여 실행 시점에 셰이더를 컴파일합니다. 문법 오류가 나면 터미널의 HLSL 컴파일 메시지를 확인하세요.

## 1. 정점에서 픽셀까지

큐브 한 면의 네 점에 순서대로 (0,0), (1,0), (1,1), (0,1)을 줬습니다. 면마다 좌표가 다시 시작합니다. 이 실습에서 정면을 향한 뒷벽은 왼쪽 아래가 (0,0), 오른쪽 위가 (1,1)입니다.

정점 셰이더에서 `o.uv = float2(0, 0);`을 아래 줄로 바꾸세요. 정점 입력과 출력의 `TEXCOORD0`을 통해 두 실수가 전달됩니다.

~~~hlsl
o.uv = i.uv;
~~~

픽셀 셰이더의 반환 줄도 다음처럼 바꿉니다. 정점 사이의 값은 래스터라이저가 보간합니다.

~~~hlsl
float2 uv = i.uv;
return float4(uv, 0, 1);
~~~

뒷벽의 왼쪽 아래는 검은색, 오른쪽 아래는 빨간색, 왼쪽 위는 초록색, 오른쪽 위는 노란색에 가까워집니다. 빨간 채널은 U, 초록 채널은 V입니다.

## 2. V축 반전 찾기

반환 직전에 `uv.y = 1.0 - uv.y;`를 추가해 보세요. 오른쪽으로 갈수록 빨간색이 늘어나는 규칙은 유지되고 위아래의 초록색만 바뀝니다. 좌측 위를 원점으로 삼아 뒷벽의 (480, 160)을 읽으면 RGB가 약 (128, 205, 0)에서 (128, 50, 0)으로 바뀝니다. 이 실험의 UV 배치는 메시에 정한 약속입니다. 이미지 파일의 첫 행이 어느 방향인지는 별도로 확인하세요.

## 도전 과제 · 면의 방향 구별하기

정점 셰이더에서 `normalMatrix`로 변환한 법선이 `i.normal`에 들어옵니다. 픽셀 셰이더에서 길이를 1로 맞춘 뒤 각 성분의 범위 [−1, 1]을 [0, 1]로 바꿔 보세요.

~~~hlsl
float3 N = normalize(i.normal);
return float4(N * 0.5 + 0.5, 1);
~~~

위쪽을 향한 바닥의 법선은 (0, 1, 0)이므로 RGB는 약 (128, 255, 128)입니다. 뒷벽에서 파란 채널이 가장 높은 이유를 설명해 보세요.

[다음 실습 · 텍스처와 밉맵](../06-Texture/)

## 실행 결과 확인

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

마지막 명령은 현재 코드를 960×540으로 실행해 `frame.ppm`에 저장합니다. 같은 이름의 파일이 있으면 덮어씁니다. CTest는 `Solution`, `Bug`, `Challenge`의 주요 픽셀을 검사합니다. `Bug`는 의도한 오류가 보이면 통과합니다. 직접 수정한 `Start`는 위의 기준 이미지와 비교하세요. 소프트웨어 렌더러와 대조하려면 실행 명령에 `--warp`를 추가합니다.

[04강의 방 장면](../04-DepthRoom/) · [공통 장면 데이터](../../Shared/scene.h) · [이론 02 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02)
