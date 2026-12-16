# HCDS Lab · Graphics Programming

[연구실](https://hcds-optix-lab.aister.chatgpt.site/) · [Fast Campus 이론 강의](https://hcds-optix-lab.aister.chatgpt.site/courses.html) · [실습 코드 내려받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/archive/refs/heads/main.zip)

**OpenGL 01 · 삼각형을 그리는 세 개의 정점**

[실습 영상 보기 · 6분 03초](https://hcds-optix-lab.aister.chatgpt.site/programming.html) · [실습 안내](OpenGL/01-Triangle/README.md) · [1080p MP4와 한국어 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/gl01-v1.0)

정점 세 개를 직접 입력하고 색을 바꾼 뒤, 빌드에 성공해도 삼각형이 사라지는 이유를 찾아봅니다. 아래 그림은 같은 프로그램을 수정하며 GPU에서 읽은 실제 결과입니다.

| [시작 코드](OpenGL/01-Triangle/Start/main.cpp) | [완성 코드](OpenGL/01-Triangle/Solution/main.cpp) | [도전 과제](OpenGL/01-Triangle/Challenge/main.cpp) |
|---|---|---|
| ![빈 화면](OpenGL/01-Triangle/Reference/Start.png) | ![파란 삼각형](OpenGL/01-Triangle/Reference/Solution.png) | ![윗점을 옮긴 삼각형](OpenGL/01-Triangle/Reference/Challenge.png) |

## 시작 방법

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**과 CMake를 설치하고 OpenGL 3.3 이상을 지원하는 드라이버를 준비합니다. 내려받은 저장소의 최상위 폴더에서 아래 명령을 실행하세요.

~~~powershell
cd OpenGL/01-Triangle
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

짙은 남색 창이 뜨면 성공입니다. Esc 키로 창을 닫고 [실습 안내](OpenGL/01-Triangle/README.md)에 따라 Start/main.cpp를 수정하세요. 처음에는 공통 코드가 창 생성과 버퍼 전송을 맡습니다. 세 가지 예제를 모두 빌드한 후에는 CTest로 결과를 확인할 수 있습니다.

## 학습 경로

아래 표는 이후 제작할 강의를 포함한 계획입니다. 두 입문 트랙 모두 C++로 호스트 코드를 작성합니다. OpenGL과 Direct3D는 그래픽스 API이며, 셰이더 언어는 각각 GLSL과 HLSL을 사용합니다.

| 입문 트랙 | 기초 | 셰이더 | 응용 | 선택할 수 있는 심화 트랙 |
|---|---|---|---|---|
| A | OpenGL | GLSL | 재질·그림자·컴퓨트 셰이더 | Vulkan, OptiX 또는 둘 다 |
| B | DirectX의 Direct3D 11 | HLSL | 재질·그림자·컴퓨트 셰이더 | Vulkan, OptiX 또는 둘 다 |

한 트랙에서 방 장면과 입자 분수를 완성하면 다음 단계를 선택합니다. 두 입문 트랙을 모두 이수할 필요는 없습니다.

- **Vulkan**에서 같은 데이터를 새 렌더러로 옮기며 자원 관리와 동기화를 배웁니다.
- **OptiX**에서 같은 장면으로 카메라 광선과 누적 렌더링을 구현합니다. 지원되는 NVIDIA GPU와 CUDA C++ 준비 실습이 필요합니다.
- **최종 프로젝트**에서 기존 렌더러와 새 렌더러를 같은 카메라로 비교합니다. 해상도, GPU, 렌더링 설정, 측정 구간을 함께 기록합니다.

## 이론 복습

[01 프리미티브와 3차원 공간 표현](https://hcds-optix-lab.aister.chatgpt.site/courses.html#01)에서 점 세 개가 면을 만드는 원리를, [03 래스터라이제이션](https://hcds-optix-lab.aister.chatgpt.site/courses.html#03)에서 면이 픽셀을 채우는 과정을 확인할 수 있습니다.
