# HCDS Lab · 그래픽스 실습 준비 5강

**첫 질문**　꼭짓점 하나에 위치 두 개와 색 세 개를 담으면, 그래픽 카드는 어디까지가 위치이고 어디부터가 색인지 어떻게 알까요? 첫 시간에는 C++ 디버거로 데이터의 크기를 잽니다. 다음에는 창을 열어 삼각형을 그리고, 마지막에는 셰이더 한 줄로 색만 바꿔 봅니다.

## 수강 순서

먼저 **[PC00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#PC00)**을 한 번 수강한 뒤 A와 B 중 한 트랙을 고르세요. 기존 04강을 마친 수강생은 같은 트랙의 셰이더 준비편으로 바로 넘어가도 됩니다.

| 트랙 | 첫 창과 삼각형 | API 입문 | 셰이더 파일 실습 | 셰이더 기초 |
| --- | --- | --- | --- | --- |
| A | [GL00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL00) | [OpenGL 01](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL01) → [04](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL04) | [GS00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GS00) | [GLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05) → [08](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL08) |
| B | [DX00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX00) | [DirectX 01](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX01) → [04](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX04) | [HS00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#HS00) | [HLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05) → [08](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX08) |

각 강의 번호를 누르면 해당 영상이 열립니다. [GitHub Releases](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/setup-v1.0)에서 준비편 MP4와 한국어 자막(SRT)을 내려받을 수도 있습니다. 영상 자체에도 자막이 표시됩니다.

| 준비편 | 수업에서 직접 해 볼 일 | 예제와 실습 |
| --- | --- | --- |
| [PC00 · 공통](https://hcds-optix-lab.aister.chatgpt.site/programming.html#PC00) | Visual Studio와 CMake를 확인하고 C++17 콘솔 프로그램을 빌드합니다. F9와 F5로 정점의 크기를 확인합니다. | [Common](Common/README.md) · [실험 1](Practice.md#pc00) |
| [GL00 · OpenGL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL00) | GLFW와 GLAD 2를 연결합니다. 컨텍스트 생성부터 정점 배치와 한 프레임 표시까지 따라가고 배경색을 바꿉니다. | [OpenGL](OpenGL/README.md) · [실험 2](Practice.md#gl00) |
| [DX00 · DirectX](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX00) | Win32 창에 Direct3D 11 장치와 스왑 체인을 연결합니다. 창 너비를 바꾸고 어떤 자원을 다시 만드는지 확인합니다. | [DirectX](DirectX/README.md) · [실험 3](Practice.md#dx00) |
| [GS00 · GLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GS00) | 두 파일의 컴파일과 링크를 구분합니다. 세미콜론 오류를 고쳐 삼각형을 노랗게 바꾸고 방의 UV로 이어갑니다. | [조각 셰이더](OpenGL/triangle.frag) · [실험 4](Practice.md#gs00) |
| [HS00 · HLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#HS00) | 한 파일의 두 진입점과 입력 레이아웃을 연결합니다. X3018 오류를 고쳐 주황색을 출력하고 방의 UV를 추적합니다. | [HLSL 파일](DirectX/triangle.hlsl) · [실험 5](Practice.md#hs00) |

## 실습 코드 받기

1. [실습 코드 ZIP](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/archive/refs/tags/setup-v1.0.zip)의 압축을 풀고 **`StartHere` 폴더**를 엽니다. 준비편은 이 안의 `Common`, `OpenGL`, `DirectX` 폴더를 사용합니다.
2. 아래 설치 절차를 마친 뒤 [공통 실습 안내](Common/README.md)를 엽니다. 개발자 PowerShell에서 해당 폴더로 이동해 `Get-ChildItem`으로 `CMakeLists.txt`와 `main.cpp`가 함께 있는지 확인합니다.
3. 트랙을 바꿀 때마다 해당 폴더 안에서 빌드합니다. GS00은 GL00에서 만든 `OpenGL` 프로젝트를, HS00은 DX00에서 만든 `DirectX` 프로젝트를 그대로 사용합니다. 처음부터 시작하려면 해당 폴더의 README를 따라 한 번 빌드하세요.
4. 영상에서 실험을 시작하면 [실습지](Practice.md)를 열어 결과를 먼저 예측해 보세요. 해설은 각 문제 아래에서 펼칠 수 있습니다.

- [A 트랙 · OpenGL 3.3과 GLSL](OpenGL/README.md)에서는 GLFW가 창과 컨텍스트를 준비하고 GLAD 2가 OpenGL 함수 주소를 가져옵니다. 정점과 조각 셰이더는 각각 [triangle.vert](OpenGL/triangle.vert)와 [triangle.frag](OpenGL/triangle.frag)에 있습니다.
- [B 트랙 · Direct3D 11과 HLSL](DirectX/README.md)에서는 Win32로 창을 만들고 Direct3D 11로 그립니다. [triangle.hlsl](DirectX/triangle.hlsl)에서 정점과 픽셀 단계에 서로 다른 진입점을 지정합니다.

API는 C++ 프로그램이 GPU에 자원과 명령을 전달하는 방법입니다. GLSL과 HLSL은 GPU가 실행할 작은 프로그램을 작성하는 언어입니다. 이번 두 예제에서는 GLSL·HLSL을 별도 앱으로 설치할 필요가 없습니다.

## 1 · Visual Studio 환경 구성

1. Windows 10 또는 11에서 [Visual Studio 설치 안내](https://learn.microsoft.com/ko-kr/cpp/build/vscpp-step-0-installation?view=msvc-170)를 따라 설치 관리자를 실행합니다. 이미 설치돼 있으면 **수정**을 엽니다. 여기서는 Visual Studio IDE를 사용합니다.
2. **워크로드 → C++를 사용한 데스크톱 개발**을 고릅니다. 오른쪽 설치 세부 정보에서 **MSVC x64/x86 빌드 도구**, **Windows 10 또는 11 SDK**, **Windows용 C++ CMake 도구**를 확인합니다. [Visual Studio의 CMake 프로젝트 안내](https://learn.microsoft.com/ko-kr/cpp/build/cmake-projects-in-visual-studio?view=msvc-170)에서 CMake 지원 항목을 확인할 수 있습니다. 설치가 끝나면 터미널을 다시 엽니다.
3. 그래픽 드라이버를 확인합니다. A는 OpenGL 3.3 Core를 지원해야 합니다. 창이 뜨면 터미널에 실제 렌더러와 지원 버전이 나옵니다. B는 `dxdiag`의 디스플레이 탭에서 기능 수준 11_0 이상을 확인합니다.
4. Visual Studio 메뉴의 **도구 → 명령줄 → 개발자 PowerShell**에서 아래 명령을 실행합니다.

```powershell
Get-Command cl.exe, cmake.exe | Select-Object Name, Source
cmake --version
cmake --help | Select-String 'Visual Studio'
```

`cl.exe`는 MSVC의 C++ 컴파일러입니다. 일반 PowerShell에 경로가 없어도 설치돼 있을 수 있으므로 개발자 PowerShell에서 확인하세요. CMake는 C++ 소스와 연결할 라이브러리 목록을 읽어서 이 PC에 맞는 빌드 프로젝트를 만듭니다.

| 설치한 IDE | 확인할 생성기 | CMake 최저 버전 |
| --- | --- | --- |
| Visual Studio 2022 | `Visual Studio 17 2022` | [3.21](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2017%202022.html) |
| Visual Studio 2026 | `Visual Studio 18 2026` | [4.2](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html) |

프로젝트의 `cmake_minimum_required(VERSION 3.20)`은 프로젝트 문법을 위한 하한입니다. 설치한 IDE의 생성기를 지원하는 버전도 만족해야 합니다. 목록에 원하는 항목이 없으면 Visual Studio Installer에서 CMake 도구를 업데이트하거나 [CMake 배포판](https://cmake.org/download/)을 설치한 후 `Get-Command cmake.exe`로 경로를 다시 확인하세요.

## 2 · 첫 실행과 오류 복구

먼저 `Common` 폴더에서 아래 명령을 실행합니다. 여기서는 Visual Studio 생성기를 사용합니다.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Debug --target VertexCheck
.\build\Debug\VertexCheck.exe
```

`Vertex stride = 20 bytes`가 나오면 첫 빌드가 끝났습니다. `cmake --open build`로 솔루션을 열고 `std::cout` 줄에 F9로 중단점을 설정합니다. Debug / x64에서 F5를 누르고 `stride` 값이 출력과 같은지 확인합니다. 이후 선택한 트랙 폴더로 이동해 해당 README의 빌드 명령을 실행합니다.

| 선택 | 추가 준비 | 실행 전 확인할 파일 |
| --- | --- | --- |
| [OpenGL 시작](OpenGL/README.md) | 최초 구성 때 GitHub 연결, GLAD 생성용 Python 3과 Jinja2 | [CMake 설정](OpenGL/CMakeLists.txt), [C++ 프로그램](OpenGL/main.cpp) |
| [DirectX 시작](DirectX/README.md) | Windows SDK의 d3d11, dxgi, d3dcompiler, user32 | [CMake 설정](DirectX/CMakeLists.txt), [C++ 프로그램](DirectX/main.cpp) |

두 그래픽스 프로그램은 `.\build\Release\Triangle.exe`로 실행합니다. 남색 창에 윗점이 산호색, 왼쪽 아래가 청록색, 오른쪽 아래가 파란색인 삼각형이 보이는지 확인합니다. 프로그램을 시작할 때 원본 셰이더 파일을 읽으므로 셰이더만 수정했다면 저장한 뒤 창을 닫고 다시 실행하세요. C++을 바꿨다면 다시 빌드합니다. 다른 PC로 옮길 때는 소스 전체를 가져가 새 빌드 폴더에서 다시 구성하세요.

| 실패 시점 | 먼저 볼 것 |
| --- | --- |
| `cmake -S .`에서 CMakeLists.txt가 없다고 나옴 | `Get-Location`과 `Get-ChildItem`으로 선택한 트랙 폴더인지 확인합니다. |
| 생성기 또는 플랫폼 오류 | `cmake --help`의 생성기 이름을 `-G`에 지정합니다. 이전 구성이 있는 경우 `-B build2`처럼 새 폴더를 사용하고 빌드와 실행 경로도 바꿉니다. |
| GLFW 또는 GLAD를 내려받지 못함 | GitHub의 codeload.github.com 접근과 연결을 확인합니다. 해시 불일치가 나면 내려받은 파일과 고정한 릴리스 버전을 대조합니다. |
| `d3d11.h` 또는 `d3dcompiler.lib`를 찾지 못함 | Windows SDK 구성 요소를 확인하고 개발자 PowerShell을 새로 엽니다. |
| 실행 직후 종료 | PowerShell에서 실행하여 셰이더 파일 경로, 오류가 난 단계와 첫 줄 번호를 확인합니다. |
| 배경만 보임 | 새 예제는 세 정점이 다 있어야 합니다. 그리기 개수, 속성 위치와 간격, 뷰포트, 앞면 방향을 차례로 확인합니다. 01강 `Start`의 남색 빈 화면은 과제 시작 상태입니다. |

## 3 · 두 구현을 나란히 읽기

| 질문 | OpenGL과 GLSL | Direct3D 11과 HLSL |
| --- | --- | --- |
| 누구에게 그리라고 할까? | GLFW로 현재 컨텍스트를 지정한 다음 GLAD를 초기화합니다. | `D3D11CreateDevice`로 장치와 컨텍스트를 받고 DXGI 스왑 체인을 창에 연결합니다. |
| 어떤 파일을 컴파일할까? | `.vert`와 `.frag`의 `main`을 각각 컴파일하고 프로그램으로 링크합니다. | `D3DCompileFromFile`에 `VSMain / vs_5_0`과 `PSMain / ps_5_0`을 각각 지정합니다. |
| 다섯 실수 중 어디부터 색일까? | VAO 속성 0은 위치, 속성 1은 색입니다. | 입력 레이아웃의 POSITION과 COLOR0이 구조체 필드에 대응합니다. |
| 정점 사이에서는 무슨 일이 생길까? | 정점 단계의 `out vec3`가 조각 단계의 `in vec3`로 보간됩니다. | `VSMain` 출력의 COLOR0이 보간되어 `PSMain`으로 들어갑니다. |
| 언제 화면에 나타날까? | `glDrawArrays(GL_TRIANGLES, 0, 3)`을 호출하고 `glfwSwapBuffers`로 표시합니다. | `Draw(3, 0)` 후 `Present`로 표시합니다. |

**직접 계산**　위치 2개와 색 3개가 한 정점입니다. float가 4바이트이므로 정점 간격은 20바이트, 색의 시작은 8바이트입니다. 두 번째 정점의 빨강은 버퍼 맨 앞에서 몇 바이트 떨어졌을까요? 정답은 20 + 8 = 28바이트입니다. [OpenGL 코드](OpenGL/main.cpp)의 `glVertexAttribPointer`와 [Direct3D 코드](DirectX/main.cpp)의 `offsetof`가 같은 배치를 나타내는지 확인하세요.

**작은 실험**　두 셰이더에서 최종 색을 다르게 바꿔 보세요. 매번 같은 색으로 출력하면 삼각형 모양은 그대로이고 내부의 그라데이션만 사라져야 합니다. 다음에는 두 프로그램의 윗점을 오른쪽으로 옮깁니다. 이제 바뀐 것은 픽셀 색 계산일까요, 정점 위치일까요?

## 4 · 01~08강으로 이어가기

1. [OpenGL 01](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL01) 또는 [DirectX 01](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX01)을 시작하려면 저장소 최상위의 `OpenGL/01-Triangle` 또는 `DirectX/01-Triangle` 폴더를 엽니다. [본 실습 실행 방법](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/tree/setup-v1.0#본-실습-01강-실행)을 참고하세요. 강의 안의 `Start`, `Solution`, `Challenge`는 이 저장소가 만든 실행 대상입니다. `--capture`도 이 저장소의 화면 저장 옵션입니다.
2. [OpenGL 02](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL02) 또는 [DirectX 02](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX02)에서 실제 정점 배치를 대조합니다. 03과 04에서 인덱스, 깊이, 변환 행렬을 추가하는 순서를 따라갑니다.
3. [GLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05)의 `send`와 `shade`를 호출하는 `main`은 [room.cpp](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/blob/shaders-v1.0/OpenGL/ShaderCommon/room.cpp)에 있습니다. [HLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05)의 `Input`, `Varying`, `project`, 상수 버퍼 선언은 [다른 room.cpp](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/blob/shaders-v1.0/DirectX/ShaderCommon/room.cpp)에 있습니다. 수업 조각을 새 셰이더에 그대로 붙이면 어떤 이름이 빠질지 찾아보세요.
4. 준비편에서는 셰이더를 외부 파일에서 읽습니다. 01~08강에서는 C++ 문자열에 셰이더가 들어 있으므로 수정한 뒤 C++까지 다시 빌드해야 합니다. 01~08강의 CTest는 지정된 참조 결과를 검사합니다. 수정한 `Start`는 직접 실행해서 결과를 비교하세요.
