# GLSL 05 · UV와 법선

[강의 영상](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05) · [같은 주제의 HLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05) · [1080p 영상과 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [실습 목록](../../README.md)

**한 면의 위아래가 뒤집혔는지 그림 파일을 읽기 전에 확인할 수 있을까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![원래 방의 색](Reference/Start.png) | ![U와 V를 표시한 방](Reference/Solution.png) | ![초록 방향이 반대인 방](Reference/Bug.png) | ![법선 방향을 표시한 방](Reference/Challenge.png) |

## 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상, OpenGL 3.3 Core 드라이버를 준비하세요. 저장소 전체를 내려받은 뒤 최상위 폴더에서 PowerShell을 엽니다.

~~~powershell
cd OpenGL/05-UVNormal
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc 키로 창을 닫습니다. [Start/main.cpp](Start/main.cpp)를 수정하고 저장한 뒤 마지막 두 명령을 반복하세요. GLSL은 C++ 문자열에 들어 있으므로 다시 빌드해야 실행 파일에 반영됩니다. 셰이더는 프로그램을 실행할 때 그래픽 드라이버가 컴파일합니다.

## 1. UV를 색으로 읽기

04강에서 만든 방이 보입니다. 이번에는 각 면의 위치를 읽을 수 있도록 색을 바꿉니다. [공통 코드](../ShaderCommon/room.cpp)의 `upload`에서 면마다 정점 네 개에 `(0,0), (1,0), (1,1), (0,1)` 순서로 UV를 붙입니다. 앞에서 본 뒷벽에서는 오른쪽으로 갈수록 U가, 위로 갈수록 V가 커집니다.

정점 셰이더에서 `send`를 채워 속성 `aUV`를 출력 변수 `uv`에 복사합니다. 같은 이름의 프래그먼트 입력으로 넘어가는 동안 값이 삼각형 내부에서 보간됩니다. 프래그먼트 셰이더의 `shade`는 U와 V를 빨강과 초록 채널에 넣습니다.

~~~glsl
// 정점 셰이더
void send() {
    uv = aUV;
}

// 프래그먼트 셰이더
vec3 shade() {
    return vec3(uv.x, uv.y, 0.0);
}
~~~

왼쪽 아래는 검정, 오른쪽 아래는 빨강, 왼쪽 위는 초록, 오른쪽 위는 노랑입니다. 뒷벽에 놓인 두 상자도 면마다 같은 네 색을 사용합니다.

## 2. 오류 재현과 복구

초록 채널만 `1.0 - uv.y`로 바꿔 보세요. 뒷벽에서 초록색의 밝은 쪽이 위에서 아래로 이동합니다. 아래 값은 왼쪽 위를 원점으로 한 실제 캡처의 8비트 RGB입니다.

| 뒷벽의 위치 | 원래 UV | V 반전 |
|---|---|---|
| 위쪽 (300, 165) | (42, 201, 0) | (42, 54, 0) |
| 아래쪽 (300, 335) | (39, 39, 0) | (39, 216, 0) |

같은 위치의 빨강은 유지되고 초록만 뒤집힙니다. V를 다시 원래 값으로 돌린 후 다음 실험을 시작하세요.

## 3. 도전 과제

모델의 로컬 법선 `aNormal`을 월드 공간으로 옮겨 `worldNormal`에 전달하세요. 07강에서 배울 변환은 `transpose(inverse(mat3(model))) * aNormal`입니다. 프래그먼트 단계에서 정규화한 뒤 `N * 0.5 + 0.5`로 각 성분의 범위를 −1~1에서 0~1로 바꿉니다.

뒷벽의 법선은 +Z 방향입니다. 따라서 (0, 0, 1)은 (0.5, 0.5, 1.0)으로 표시됩니다. 바닥과 왼쪽 벽의 색도 먼저 예측한 다음 [풀이](Challenge/main.cpp)와 비교하세요.

## 결과 검증

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

[자동 검사](CheckFrame.cmake)는 완성·오류·도전 예제가 각각 의도한 화면을 출력하는지 검사합니다. 편집한 Start의 결과는 960×540 해상도의 `frame.ppm`을 [기준 화면](Reference)과 비교해 확인하세요.

[방과 카메라](../../Shared/scene.h) · [GLSL 입력과 출력](../ShaderCommon/room.cpp) · [창과 캡처](../Common/lab.cpp)
