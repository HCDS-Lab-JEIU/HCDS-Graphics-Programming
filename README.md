# HCDS Lab · 그래픽스 API 입문

[강의실](https://hcds-optix-lab.aister.chatgpt.site/programming.html) · [실습 코드 전체 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/archive/refs/heads/main.zip) · [MP4 8편과 한국어 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0) · [Fast Campus 이론 15강](https://hcds-optix-lab.aister.chatgpt.site/courses.html)

두 트랙 중 **한 가지를 골라 4강**을 따라가세요. C++로 세 점을 찍는 일부터 시작해 노란 상자와 파란 상자가 겹치는 방을 완성합니다. 각 수업에서 코드 한 곳을 일부러 바꾸어 그림이 왜 달라지는지 확인합니다.

| 강의 | A · OpenGL 3.3 / GLSL | B · Direct3D 11 / HLSL | 직접 확인할 질문 |
|---|---|---|---|
| 01 첫 삼각형 | [재생 6:03](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL01) · [GL01 코드](OpenGL/01-Triangle) | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX01) · [DX01 코드](DirectX/01-Triangle) | 정점 두 개만 읽으면 무엇이 보일까요? |
| 02 정점과 색 | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL02) · [GL02 코드](OpenGL/02-VertexColor) | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX02) · [DX02 코드](DirectX/02-VertexColor) | 색의 시작 위치가 8바이트인 이유는 뭘까요? |
| 03 인덱스 큐브 | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL03) · [GL03 코드](OpenGL/03-IndexedCube) | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX03) · [DX03 코드](DirectX/03-IndexedCube) | 삼각형 12개에 번호는 몇 개일까요? |
| 04 깊이와 카메라 | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL04) · [GL04 코드](OpenGL/04-DepthRoom) | [재생 5:10](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX04) · [DX04 코드](DirectX/04-DepthRoom) | 순서를 바꿔도 앞의 상자가 보일까요? |

| 01 · 정점 | 02 · 보간 | 03 · 인덱스 | 04 · 깊이 |
|---|---|---|---|
| ![첫 삼각형](OpenGL/01-Triangle/Reference/Solution.png) | ![RGB 삼각형](OpenGL/02-VertexColor/Reference/Solution.png) | ![세 면이 보이는 큐브](OpenGL/03-IndexedCube/Reference/Solution.png) | ![두 상자가 놓인 방](OpenGL/04-DepthRoom/Reference/Solution.png) |

## 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상을 준비합니다. A는 OpenGL 3.3 Core를 지원하는 그래픽 드라이버를 사용합니다. B는 DirectX의 Direct3D 11을 사용합니다.

저장소 전체를 내려받아 압축을 풀고 최상위 폴더에서 PowerShell을 여세요. 아래 첫 줄은 A 트랙용입니다. B 트랙은 첫 줄을 `cd DirectX/01-Triangle`로 바꾸세요.

~~~powershell
cd OpenGL/01-Triangle
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

1강에서 남색 창이 뜨면 준비가 끝났습니다. Esc 키로 창을 닫으세요. 강의별 폴더의 README를 보며 `Start/main.cpp`를 수정하고 저장한 뒤 마지막 두 명령을 다시 실행합니다. 영상의 실행 화면은 실행 파일 이름 뒤에 `--capture frame.ppm`을 붙여 저장한 GPU 출력입니다.

- **Start**에서 과제를 직접 구현하고 **Solution**과 비교합니다. **Challenge**에는 마지막 실험의 풀이가 있습니다.
- **Reference**에서 세 단계의 예상 화면을 확인하세요. 4강은 순서를 바꾼 도전 과제와 완성 예제의 결과가 같아야 합니다.
- **[Shared/scene.h](Shared/scene.h)**에서 3·4강의 도형과 카메라를 살펴보세요. 두 API의 코드와 공통 데이터를 함께 두어야 빌드됩니다.

전체 예제의 검사를 실행하려면 강의 폴더에서 다음 명령을 사용하세요. 시작 코드를 수정했다면 강의 안내에 적힌 검사 대상을 확인하세요.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

## 입문 다음 단계

후속 실습은 A의 GLSL과 B의 HLSL에서 각각 텍스처와 조명, 재질과 그림자, 컴퓨트 셰이더를 다룰 계획입니다. 어느 경로에서든 Vulkan과 OptiX 중 하나 또는 둘 다 선택할 수 있습니다. OptiX 실습에는 지원되는 NVIDIA GPU와 CUDA C++ 환경이 필요합니다.

[이론 01 프리미티브와 3차원 공간 표현](https://hcds-optix-lab.aister.chatgpt.site/courses.html#01) · [이론 02 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02) · [이론 03 래스터라이제이션](https://hcds-optix-lab.aister.chatgpt.site/courses.html#03)
