# GLSL 07 · 확산 조명

[강의 영상](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL07) · [같은 주제의 HLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX07) · [1080p 영상과 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [실습 목록](../../README.md)

**같은 방향의 빛을 비추는데 상자를 늘리는 방식에 따라 옆면이 왜 어두워질까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![면 구별이 어려운 단색 상자](Reference/Start.png) | ![역전치 법선과 확산 조명](Reference/Solution.png) | ![잘못된 법선으로 어두워진 옆면](Reference/Bug.png) | ![광원 방향을 바꾼 방](Reference/Challenge.png) |

## 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상, OpenGL 3.3 Core 드라이버를 준비하세요. 저장소 전체를 내려받은 뒤 최상위 폴더에서 PowerShell을 엽니다.

~~~powershell
cd OpenGL/07-Diffuse
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc 키로 창을 닫습니다. [Start/main.cpp](Start/main.cpp)를 수정하고 저장한 뒤 마지막 두 명령을 반복하세요. GLSL은 C++ 문자열에 들어 있으므로 다시 빌드해야 실행 파일에 반영됩니다. 셰이더는 프로그램을 실행할 때 그래픽 드라이버가 컴파일합니다.

## 1. 표면과 수직인 방향 보존하기

시작 화면에서 `return tint.rgb;`는 물체마다 한 가지 색만 출력합니다. 노란 상자의 앞면과 옆면이 같은 밝기여서 두 면 사이의 모서리를 구별하기 어렵습니다.

이번에는 노란 상자의 변환 순서를 달리했습니다. [공통 코드](../ShaderCommon/room.cpp)에서 `T × S × R`을 적용하므로 먼저 Y축으로 −0.60라디안 회전하고, 그다음 축별로 (0.96, 0.83, 0.42)만큼 늘이거나 줄여 방에 배치합니다. 이렇게 하면 면이 기운 상태에서 비균일한 스케일을 받습니다.

표면의 접선 `t`와 법선 `n`은 수직이므로 `dot(n, t) = 0`입니다. 모델 행렬에서 평행이동을 제외한 3×3 행렬을 M이라 할 때, 접선은 M·t로 변합니다. 법선을 역전치 행렬로 바꾸면 두 방향이 계속 직교합니다.

~~~text
dot((M⁻¹)ᵀ n, M t) = nᵀ M⁻¹ M t = nᵀ t = 0
~~~

정점 셰이더의 `send`에 다음을 작성하세요. [역행렬](https://docs.gl/sl4/inverse)이 필요하므로 어느 축의 스케일도 0으로 놓지 마세요.

~~~glsl
mat3 M = mat3(model);
mat3 normalMatrix = transpose(inverse(M));
worldNormal = normalMatrix * aNormal;
~~~

## 2. 램버트 확산 조명 계산하기

프래그먼트 셰이더의 `shade`를 다음과 같이 채웁니다. 보간된 법선을 다시 정규화하고 월드 공간에서 **표면이 광원을 향하는 방향**을 L로 둡니다. 내적은 두 단위 벡터 사이의 코사인입니다. 빛이 표면 뒤에 있으면 확산 성분을 0으로 제한합니다.

~~~glsl
if (objectID == 5) return vec3(1.0);
vec3 N = normalize(worldNormal);
vec3 L = normalize(vec3(-0.6, 0.8, 1.0));
float diffuse = max(dot(N, L), 0.0);
return tint.rgb * (0.18 + 0.82 * diffuse);
~~~

물체 색 `tint.rgb`에 각 면이 빛을 향하는 정도를 반영합니다. 0.18은 어두운 면을 관찰하기 위한 고정 바탕 밝기입니다. 흰 패널은 별도로 흰색을 출력합니다. 광원의 방향은 L이 결정하며 이 실습에서는 다른 물체가 빛을 가리는 그림자를 계산하지 않습니다.

## 3. 오류 재현과 복구

`normalMatrix`를 M으로 바꿔 실행하세요. 노란 상자의 오른쪽 면은 특히 어두워집니다. 정규화는 길이만 고치므로 방향이 기운 문제는 그대로 남습니다. 역전치 식을 복구해 비교하세요.

## 4. 도전 과제

L의 첫 성분을 −0.6에서 +0.6으로 바꿉니다. 노란 상자의 어느 면이 더 밝아질까요? 아래 표는 왼쪽 위를 원점으로 삼은 캡처의 RGB입니다.

| 표본 | 역전치 | 모델 행렬 사용 | 빛 방향 변경 |
|---|---|---|---|
| 노란 상자 앞면 (360, 355) | (213, 160, 32) | (200, 150, 30) | (162, 122, 24) |
| 노란 상자 오른쪽 (515, 370) | (123, 92, 18) | (46, 34, 7) | (218, 164, 33) |

추가 실험으로 균일 스케일을 적용한 뒤 두 법선 변환 방식의 결과를 비교해 보세요.

## 결과 검증

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

[자동 검사](CheckFrame.cmake)는 완성·오류·도전 예제가 각각 의도한 화면을 출력하는지 검사합니다. 편집한 Start의 결과는 960×540 해상도의 `frame.ppm`을 [기준 화면](Reference)과 비교해 확인하세요.

[방과 카메라](../../Shared/scene.h) · [GLSL 입력과 출력](../ShaderCommon/room.cpp) · [창과 캡처](../Common/lab.cpp)
