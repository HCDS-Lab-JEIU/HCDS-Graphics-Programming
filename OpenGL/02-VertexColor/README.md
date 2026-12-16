# OpenGL 02 · 정점 버퍼와 색 보간

[HCDS Lab에서 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL02) · [GitHub에서 영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0)

**세 점에 빨강, 초록, 파랑만 넣었는데 왜 가운데가 회색일까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [도전](Challenge/main.cpp) |
|---|---|---|
| ![빈 남색 화면](Reference/Start.png) | ![세 꼭짓점의 색이 섞이는 삼각형](Reference/Solution.png) | ![윗점이 하얀 삼각형](Reference/Challenge.png) |

## 준비와 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상과 OpenGL 3.3 Core를 지원하는 드라이버를 준비합니다. 저장소 전체를 내려받고 최상위 폴더에서 PowerShell을 여세요. 이 강의는 [OpenGL 공통 코드](../Common)를 사용합니다.

~~~powershell
cd OpenGL/02-VertexColor
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

창을 닫을 때는 Esc 키를 누릅니다. [Start/main.cpp](Start/main.cpp)를 수정할 때마다 저장하고 마지막 두 명령을 다시 실행하세요.

## 1. 정점 하나의 크기 구하기

[1강](../01-Triangle)과 동일한 위치에 색을 붙였습니다. 배열 한 줄이 정점 하나입니다. `float` 하나가 4바이트이므로 같은 속성의 다음 값으로 건너뛰는 간격은 20바이트입니다.

| 입력 | 셰이더 위치 | 성분 수 | 첫 바이트 | 다음 정점까지 |
|---|---:|---:|---:|---:|
| x, y | 0 | 2 | 0 | 20 |
| R, G, B | 1 | 3 | 8 | 20 |

[정점 셰이더](../Common/shaders.cpp)의 `triangleVS`에서 두 입력의 위치를 찾으세요. `vertices`는 CPU에 있는 숫자 15개입니다. 시작 상태에서는 아직 VAO가 없어 `draw`가 그리기 명령을 건너뜁니다.

## 2. GPU로 전송하기

`setup`의 첫 번째 TODO에서 VAO를 만들고 바인딩합니다. 이어서 VBO를 준비해 배열 전체를 복사합니다.

~~~cpp
glGenVertexArrays(1, &m.vao);
glBindVertexArray(m.vao);
glGenBuffers(1, &m.vbo);
glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices),
             vertices, GL_STATIC_DRAW);
~~~

VBO는 정점 데이터를 보관합니다. VAO는 각 입력을 어느 버퍼에서 어떤 간격으로 읽을지 기억합니다. 이 예제에서는 `glVertexAttribPointer`를 호출할 때 바인딩된 버퍼가 각 속성에 연결됩니다.

## 3. 두 속성 연결하기

두 번째 TODO에는 `glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, nullptr)`와 `glEnableVertexAttribArray(0)`를 작성하세요. 먼저 `const GLsizei stride = 5 * sizeof(float);`를 선언합니다. 이 단계까지만 실행하면 아직 색 배열을 사용하지 않아 삼각형이 검게 보입니다.

세 번째 TODO에는 위치 1의 색 입력을 연결합니다.

~~~cpp
const auto offset = 2 * sizeof(float);
const auto rgb = reinterpret_cast<const void*>(offset);
glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                      stride, rgb);
glEnableVertexAttribArray(1);
~~~

마지막 인수는 버퍼의 시작점에서 몇 바이트를 건너뛸지 지정합니다. `offset`을 0으로 바꿔 보세요. 코드가 실행돼도 색이 이상해집니다. R, G, B 자리에 x, y, R이 전달되기 때문입니다. 다시 8바이트로 복구하세요.

## 도전 과제

윗점의 파란색만 흰색으로 바꿉니다. 위치를 그대로 두고 바꾸어야 할 수를 찾아보세요. 무게중심의 색은 어떻게 변할까요?

<details>
<summary>풀이와 검산</summary>

세 번째 정점의 색을 `1, 1, 1`로 수정합니다. 세 정점의 클립 좌표 w가 같아 무게중심에서 세 색의 기여도는 각각 1/3입니다. 파란 윗점일 때는 RGB가 약 (85, 85, 85)이고 하얀 윗점일 때는 약 (170, 170, 85)입니다.

</details>

## 직접 검산하기

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

CTest는 제공된 완성 코드와 도전 코드의 960 × 540 GPU 결과를 검사합니다. 직접 편집한 Start는 마지막 명령으로 캡처한 뒤 위 기준 화면과 비교하세요. 픽셀 좌표는 왼쪽 위에서 시작하며, 색 채널은 0~255 범위입니다.

[픽셀 검사](CheckFrame.cmake)에서는 화면의 정중앙이 아니라 삼각형의 무게중심에 가까운 (480, 301)을 사용합니다.

다음 강의 · [인덱스로 정육면체 그리기](../03-IndexedCube)
