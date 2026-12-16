# OpenGL 04 · 행렬과 깊이 테스트

[HCDS Lab에서 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL04) · [GitHub에서 영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0)

**노란 상자가 앞에 있는데 왜 파란 상자가 노란 상자를 가릴까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [도전](Challenge/main.cpp) |
|---|---|---|
| ![잘못된 가림 순서](Reference/Start.png) | ![가까운 노란 상자가 앞에 있는 방](Reference/Solution.png) | ![그리는 순서를 바꿔도 같은 방](Reference/Challenge.png) |

## 준비와 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상과 OpenGL 3.3 Core를 지원하는 드라이버를 준비합니다. 저장소 전체를 내려받고 최상위 폴더에서 PowerShell을 여세요. 이 강의는 [OpenGL 공통 코드](../Common)와 [장면 데이터](../../Shared/scene.h)를 사용합니다.

~~~powershell
cd OpenGL/04-DepthRoom
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

창을 닫을 때는 Esc 키를 누릅니다. [Start/main.cpp](Start/main.cpp)를 수정할 때마다 저장하고 마지막 두 명령을 다시 실행하세요.

## 1. 뒤에 그린 상자가 앞에 보이는 원인

[장면 데이터](../../Shared/scene.h)의 `room`에는 방의 벽과 두 상자가 들어 있습니다. 가까운 노란 상자를 제출한 뒤 먼 파란 상자를 제출합니다. 시작 코드의 깊이 테스트는 꺼져 있어 나중에 그린 파란 상자가 가까운 노란 상자 위에 덮입니다. [3강](../03-IndexedCube)에서 배운 뒷면 제거는 앞을 향하는 두 물체 중 무엇이 가까운지 판정하지 않습니다.

## 2. 깊이 테스트 켜기

첫 TODO에서 `glDisable(GL_DEPTH_TEST);`를 지우고 아래 세 줄을 적습니다.

~~~cpp
glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);
glClear(GL_DEPTH_BUFFER_BIT);
~~~

공통 코드가 깊이 버퍼를 갖는 창과 색 버퍼 초기화를 준비합니다. 여기서는 프레임마다 그리기를 시작하기 전에 깊이 버퍼를 기본값 1로 지웁니다. 새 깊이가 저장된 값보다 작을 때만 색과 깊이를 갱신합니다. 이 예제의 투영에서는 카메라에 가까울수록 깊이가 작습니다.

## 3. 셰이더에 행렬 전달하기

[정점 셰이더](../Common/shaders.cpp)의 `roomVS`는 열벡터를 사용합니다. 먼저 모델 행렬로 물체를 배치하고, 뷰 행렬로 카메라 공간에 옮긴 뒤, 투영 행렬로 클립 공간에 보냅니다.

~~~glsl
gl_Position = projection * view * model * vec4(position, 1.0);
~~~

`scene::projection(aspect, false)`의 두 번째 인수는 OpenGL용 깊이 범위를 선택합니다. 기본 OpenGL에서 원근 나눗셈 뒤의 깊이 범위는 −1부터 1이며, 기본 뷰포트 변환에서 0부터 1로 옮깁니다.

두 번째 TODO에 있던 `m.matrix` 두 줄을 아래 코드로 교체하세요. `m.uniform`은 셰이더의 유니폼 위치를 찾습니다. 행렬을 하나씩 보내며, 공통 데이터가 이미 열 우선 순서이므로 전치하지 않습니다.

~~~cpp
glUniformMatrix4fv(m.uniform("view"),
                   1, GL_FALSE, v.m);
glUniformMatrix4fv(m.uniform("projection"),
                   1, GL_FALSE, p.m);
~~~

세 번째 TODO에서 각 상자를 그리기 직전에 아래 한 번의 호출로 모델 행렬을 갱신합니다. `m.matrix("model", ...)` 호출은 지웁니다. 같은 행렬을 직접 보내므로 이번 교체 전후에는 결과가 그대로여야 합니다.

~~~cpp
glUniformMatrix4fv(m.uniform("model"),
                   1, GL_FALSE, obj.model.m);
~~~

## 도전 과제

`reverse`를 `true`로 바꾸고 장면을 다시 실행합니다. 같은 결과가 나오는지 먼저 확인한 뒤, 깊이 테스트를 끄고 순서를 바꾸어 차이를 관찰합니다.

<details>
<summary>풀이와 검산</summary>

이 방의 불투명한 표면들은 깊이가 서로 다른 곳에서 겹칩니다. 깊이 테스트를 켜면 가까운 물체가 이기므로 그리는 순서를 바꾸어도 노란 상자가 보입니다. 반투명 표면이나 두 표면의 깊이가 같은 경우까지 같은 결론을 적용할 수는 없습니다.

</details>

## 직접 검산하기

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

CTest는 제공된 완성 코드와 도전 코드의 960 × 540 GPU 결과를 검사합니다. 직접 편집한 Start는 마지막 명령으로 캡처한 뒤 위 기준 화면과 비교하세요. 픽셀 좌표는 왼쪽 위에서 시작하며, 색 채널은 0~255 범위입니다.

완성 화면의 (480, 350)은 노란색에 가까운 RGB (229, 172, 34)이고, 초기 화면에서는 파란색에 가까운 (23, 102, 189)입니다. [픽셀 검사](CheckFrame.cmake)는 제출 순서를 바꿔도 주요 지점의 색이 유지되는지 확인합니다.

두 완성 화면 전체를 비교하려면 CTest 실행 뒤 같은 폴더에서 다음 명령을 실행하세요. 같은 장치에서 두 파일의 해시가 일치하면 모든 픽셀이 같습니다.

~~~powershell
Get-FileHash .\build\Solution.ppm, .\build\Challenge.ppm
~~~

연계 이론 · [카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02) · [래스터라이제이션](https://hcds-optix-lab.aister.chatgpt.site/courses.html#03)
