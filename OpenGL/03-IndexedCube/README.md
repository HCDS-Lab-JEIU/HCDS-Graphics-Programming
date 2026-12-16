# OpenGL 03 · 인덱스로 정육면체 그리기

[HCDS Lab에서 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL03) · [GitHub에서 영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0)

**모서리 꼭짓점이 여덟 개인 정육면체에 왜 정점 24개와 인덱스 36개를 쓸까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [도전](Challenge/main.cpp) |
|---|---|---|
| ![앞면 하나](Reference/Start.png) | ![파란색 계열의 바깥 세 면](Reference/Solution.png) | ![주황색과 자주색, 금색의 안쪽 세 면](Reference/Challenge.png) |

## 준비와 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상과 OpenGL 3.3 Core를 지원하는 드라이버를 준비합니다. 저장소 전체를 내려받고 최상위 폴더에서 PowerShell을 여세요. 이 강의는 [OpenGL 공통 코드](../Common)와 [장면 데이터](../../Shared/scene.h)를 사용합니다.

~~~powershell
cd OpenGL/03-IndexedCube
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

창을 닫을 때는 Esc 키를 누릅니다. [Start/main.cpp](Start/main.cpp)를 수정할 때마다 저장하고 마지막 두 명령을 다시 실행하세요.

## 1. 첫 번째 면 읽기

[장면 데이터](../../Shared/scene.h)의 `cube`와 `indices`를 나란히 보세요. 한 모서리에서 만나는 세 면에 서로 다른 색을 부여하려고 같은 위치에도 정점을 세 개씩 두었습니다. 면 하나마다 네 정점이 있으니 모두 24개입니다.

첫 면을 그리는 두 삼각형은 `0, 1, 2`와 `0, 2, 3`입니다. 두 삼각형이 정점 0과 2를 공유합니다. 삼각형 두 개에 인덱스 여섯 개, 여섯 면에는 인덱스 36개가 필요합니다. 시작 코드에서는 버퍼를 모두 준비하되 앞의 여섯 인덱스만 그립니다.

## 2. EBO 연결하기

[2강](../02-VertexColor)의 정점 속성 연결 코드는 `lab::vertices` 안에 있습니다. 이번에는 한 정점이 위치 세 값과 색 세 값으로 이루어집니다. `lab::indices` 호출을 지우고 아래 코드로 인덱스 버퍼를 직접 생성하세요.

~~~cpp
glGenBuffers(1, &m.ebo);
glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
glBufferData(GL_ELEMENT_ARRAY_BUFFER,
             sizeof(scene::indices),
             scene::indices, GL_STATIC_DRAW);
~~~

원소 하나가 16비트이므로 업로드하는 크기는 72바이트입니다. EBO 연결은 현재 VAO에 기록됩니다. 다른 VAO로 바꾸거나 EBO를 해제하기 전에 이 연결을 확인하세요.

## 3. 보이는 면 고르기

두 번째 TODO에 아래 호출을 추가합니다. 외부에서 정면으로 봤을 때 꼭짓점이 반시계 방향인 면을 앞면으로 정하고 뒷면을 제외합니다.

~~~cpp
glEnable(GL_CULL_FACE);
glCullFace(GL_BACK);
glFrontFace(GL_CCW);
~~~

세 번째 TODO의 그리기 개수를 먼저 12로 바꿔 보세요. 앞면과 오른쪽 면만 그려집니다. 삼각형이 열두 개이더라도 함수에 넘기는 개수는 **인덱스 36개**입니다.

~~~cpp
glDrawElements(GL_TRIANGLES, 36,
               GL_UNSIGNED_SHORT, nullptr);
~~~

`GL_UNSIGNED_SHORT`는 `std::uint16_t` 배열과 짝을 이룹니다. 마지막 인수는 EBO 안의 바이트 오프셋입니다. `nullptr`를 사용하면 첫 항목부터 읽습니다. 버퍼 끝을 넘는 개수는 지정하지 마세요.

## 도전 과제

정점과 인덱스를 그대로 두고 앞면 판정만 뒤집어 보세요. 정육면체가 열린 상자처럼 보이는 이유를 설명할 수 있나요?

<details>
<summary>풀이와 검산</summary>

`glFrontFace(GL_CW);`로 바꿉니다. 지금까지 보이던 바깥 면이 제외되며, 반대쪽 세 면의 안쪽이 보입니다. 카메라가 상자 안으로 이동한 것은 아닙니다.

</details>

## 직접 검산하기

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

CTest는 제공된 완성 코드와 도전 코드의 960 × 540 GPU 결과를 검사합니다. 직접 편집한 Start는 마지막 명령으로 캡처한 뒤 위 기준 화면과 비교하세요. 픽셀 좌표는 왼쪽 위에서 시작하며, 색 채널은 0~255 범위입니다.

완성 화면에서 (330, 200)은 밝은 파랑, (570, 200)은 진한 파랑, (480, 130)은 하늘색입니다. 도전 과제에서는 왼쪽 주황색, 뒤쪽 자주색, 아래쪽 금색 면을 확인하세요. [픽셀 검사](CheckFrame.cmake)는 두 경우의 서로 다른 내부 지점을 읽습니다.

다음 강의 · [행렬과 깊이 테스트](../04-DepthRoom)
