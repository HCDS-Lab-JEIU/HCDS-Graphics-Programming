# HCDS Lab · 공통 00 · 첫 C++ 프로젝트

[PC00 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#PC00) · [공통 실습과 해설](../Practice.md#pc00) · [전체 수강 순서](../README.md)

삼각형의 꼭짓점 하나에 위치와 색을 함께 저장합니다. 다음 꼭짓점으로 넘어가려면 메모리에서 몇 바이트를 건너뛰어야 할까요? 직접 작은 프로그램을 만들고 디버거에서 답을 확인해 봅시다.

**준비할 파일**　[CMakeLists.txt](CMakeLists.txt)와 [main.cpp](main.cpp) 두 개입니다. 빈 폴더에서 시작하려면 이 두 파일의 내용을 직접 입력해 같은 폴더에 UTF-8로 저장합니다. 예제를 바로 실행하려면 이 README가 있는 `Common` 폴더에서 시작하세요.

## 1. 개발 도구 설치하기

1. Windows 10 또는 11에서 [Visual Studio 설치 관리자](https://learn.microsoft.com/ko-kr/cpp/build/vscpp-step-0-installation?view=msvc-170)를 엽니다. Visual Studio가 이미 설치돼 있다면 **수정**을 클릭합니다.
2. **워크로드 → C++를 사용한 데스크톱 개발**을 선택합니다. 설치 세부 정보에서 **MSVC x64/x86 빌드 도구**, **Windows 10 또는 11 SDK**, **Windows용 C++ CMake 도구**를 확인합니다. 설치가 끝나면 Visual Studio를 엽니다.
3. **도구 → 명령줄 → 개발자 PowerShell**을 열고 아래 명령을 한 줄씩 실행합니다.

```powershell
Get-Command cl.exe, cmake.exe | Select-Object Name, Source
cmake --version
cmake --help | Select-String 'Visual Studio'
```

첫 명령은 C++ 컴파일러와 CMake를 어디에서 실행하는지 보여줍니다. 다음 두 명령으로 CMake 버전과 현재 설치한 IDE의 프로젝트를 만들 수 있는지 확인합니다.

| 설치한 IDE | 생성기 이름 | 필요한 CMake 버전 |
| --- | --- | --- |
| Visual Studio 2022 | `Visual Studio 17 2022` | [3.21 이상](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2017%202022.html) |
| Visual Studio 2026 | `Visual Studio 18 2026` | [4.2 이상](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html) |

프로젝트에 기록한 `3.20`은 CMake 문법에 필요한 최소 버전입니다. 각 Visual Studio 생성기를 쓰려면 위 표의 버전도 확인하세요.

## 2. 두 파일의 역할 알아보기

[main.cpp](main.cpp)의 배열은 `x, y, red, green, blue` 순서로 저장됩니다. 배열 한 개가 꼭짓점 한 개입니다. 이 배열들을 빈틈없이 연달아 놓는다면 `sizeof(vertex)`가 곧 두 꼭짓점의 시작 위치 사이의 간격, 즉 스트라이드입니다.

[CMakeLists.txt](CMakeLists.txt)의 `add_executable(VertexCheck main.cpp)`는 어떤 소스에서 어떤 실행 파일을 만들지 정합니다. `target_compile_features`는 C++17 이상을 요청합니다. 마지막 줄은 Visual Studio에서 솔루션을 처음 열 때 실행할 프로젝트를 지정합니다.

## 3. 직접 빌드하고 실행하기

개발자 PowerShell에서 `Set-Location`으로 두 파일을 넣은 폴더로 이동합니다. 저장소 최상위에서 시작했다면 `Set-Location .\StartHere\Common`을 실행합니다. 다음 명령은 Visual Studio 생성기를 기준으로 합니다.

```powershell
Get-ChildItem
cmake -S . -B build -A x64
cmake --build build --config Debug --target VertexCheck
.\build\Debug\VertexCheck.exe
```

- 첫 줄 결과에 `CMakeLists.txt`와 `main.cpp`가 모두 있어야 합니다. 확장자 끝에 `.txt`가 더 붙지 않았는지 확인합니다.
- 둘째 줄은 현재 폴더의 소스와 설정을 사용해 `build`에 x64 프로젝트를 생성합니다. 출력에서 `Building for: Visual Studio`를 확인합니다.
- 셋째 줄은 `Debug` 구성으로 컴파일하고 실행 파일을 만듭니다.
- 마지막 줄에서 **Vertex stride = 20 bytes**가 보이면 첫 실습에 성공했습니다. 이 환경에서 `float` 하나는 4바이트입니다. 숫자 다섯 개가 20바이트를 차지합니다.

## 4. 출력 직전에 멈춰 보기

```powershell
cmake --open build
```

1. Visual Studio 상단에서 **Debug / x64**를 확인합니다. 솔루션 탐색기에서 **VertexCheck → 소스 파일 → main.cpp**를 엽니다.
2. `std::cout` 줄에 커서를 놓고 **F9**를 누릅니다. 왼쪽 여백에 빨간 중단점이 생겨야 합니다.
3. **F5**로 실행합니다. 출력 전 멈추면 `stride`에 마우스를 올려 값이 20인지 확인합니다. **F5**를 다시 눌러 끝까지 실행합니다.
4. 배열 마지막 값 뒤에 `, 1.0f`를 넣어 투명도를 추가하고 저장합니다. **F5**로 다시 실행하고 다시 빌드할지 물으면 빌드를 선택합니다. 이번에는 어떤 값이 나올까요?

**확인**　위치 두 개와 색 네 개를 저장하면 6 × 4 = 24바이트가 됩니다. `vertex[]`가 초기값 수에 따라 배열의 길이를 정하므로 `sizeof`를 직접 고칠 필요가 없습니다. 실험이 끝나면 마지막 값을 제거해 원래의 다섯 값으로 복구합니다.

## 문제가 생기면

| 증상 | 확인할 순서 |
| --- | --- |
| `cl.exe`를 찾을 수 없음 | 설치 후 새로 연 개발자 PowerShell에서 확인합니다. 계속 나오지 않으면 설치 관리자의 MSVC 항목을 점검합니다. |
| 생성기가 없거나 `-A x64`를 지원하지 않음 | `cmake --help`에서 생성기 이름을 찾고 아래의 명시적 구성 명령을 사용합니다. |
| 프로그램이 보이지 않음 | 빌드 단계에서 나온 첫 오류를 확인하고 구성 이름이 `Debug`인지, 경로가 `build\Debug`인지 대조합니다. |
| F5를 눌러도 멈추지 않음 | VertexCheck를 시작 프로젝트로 지정하고 Debug 구성에서 `std::cout` 줄에 중단점을 다시 설정합니다. |

Visual Studio 2026을 명시하려면 다음 명령을 사용합니다. 2022를 쓴다면 생성기 이름만 `Visual Studio 17 2022`로 바꿉니다. 기존 빌드 폴더에 저장된 다른 생성기 설정과 섞이지 않도록 `build-vs` 폴더를 사용합니다.

```powershell
cmake -S . -B build-vs -G "Visual Studio 18 2026" -A x64
cmake --build build-vs --config Debug --target VertexCheck
.\build-vs\Debug\VertexCheck.exe
cmake --open build-vs
```

이제 [A · OpenGL 00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL00) 또는 [B · DirectX 00](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX00)을 선택하세요. 다음 예제에서 정점 한 개의 간격은 20바이트이고 첫 번째 색은 두 위치 값 뒤의 8바이트 지점에서 시작합니다.
