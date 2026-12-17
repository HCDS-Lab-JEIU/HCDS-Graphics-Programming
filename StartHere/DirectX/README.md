# Direct3D 11과 HLSL로 그리는 첫 삼각형

[DX00 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX00) · [DirectX 실습과 해설](../Practice.md#dx00) · [HS00 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#HS00) · [전체 수강 순서](../README.md)

이 예제에서는 Windows 창을 하나 열고 정점 세 개를 GPU에 전달합니다. 창 크기를 바꿔도 정점 버퍼와 셰이더는 계속 재사용합니다. 내려받은 예제로 시작할 때는 `StartHere/DirectX` 폴더를 사용합니다.

## 1. 빈 폴더에서 시작하기

Windows 10/11에서 Visual Studio Installer를 열고 **C++를 사용한 데스크톱 개발**을 선택합니다. 설치 세부 정보에서 MSVC x64/x86 빌드 도구, Windows SDK, Windows용 C++ CMake 도구를 확인합니다. GPU와 드라이버는 Direct3D 기능 수준 11.0 이상을 지원해야 합니다.

1. 새 폴더 `FirstD3D11`을 만들고 이 예제의 `CMakeLists.txt`, `triangle.hlsl`, `main.cpp` 세 파일을 같은 위치에 둡니다. 직접 입력할 때는 UTF-8로 저장합니다.
2. Visual Studio의 **개발자 PowerShell**에서 이 폴더로 이동합니다. 아래 명령은 Visual Studio 생성기를 사용합니다. 설치한 Visual Studio에 맞는 [CMake 생성기와 버전](../README.md)을 확인합니다. Visual Studio 2022에는 CMake 3.21 이상, 2026에는 4.2 이상이 필요합니다.
3. 아래 명령을 한 줄씩 실행하고 각 단계에서 오류가 없는지 확인합니다.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
.\build\Release\Triangle.exe
```

생성 단계는 빌드할 파일과 링크할 라이브러리를 결정합니다. 빌드 단계는 C++ 코드를 컴파일하고 연결합니다. **창을 열 때** `D3DCompileFromFile`이 원본 `triangle.hlsl`을 두 번 읽습니다. 정점 단계는 `VSMain`과 `vs_5_0`, 픽셀 단계는 `PSMain`과 `ps_5_0`을 사용합니다. [Microsoft의 파일 컴파일 설명](https://learn.microsoft.com/en-us/windows/win32/api/d3dcompiler/nf-d3dcompiler-d3dcompilefromfile)

처음 보이는 화면은 960 × 540의 짙은 남색 바탕입니다. 삼각형 꼭짓점은 위가 산호색, 왼쪽 아래가 청록색, 오른쪽 아래가 파란색입니다. 중앙에서는 세 색이 섞입니다. 창을 늘렸다 줄이고, 최소화했다가 복원해 보세요. 삼각형은 화면 비율에 맞춰 가로세로로 늘어납니다.

## 2. 정점 하나를 끝까지 따라가기

| 확인할 코드 | 확인할 내용 |
| --- | --- |
| `CMakeLists.txt` | `user32`는 창, `d3d11`은 장치와 그리기, `dxgi`는 화면 표시, `d3dcompiler`는 HLSL 컴파일에 연결합니다. |
| `main.cpp`의 `initialize` | `D3D11CreateDevice`로 장치와 컨텍스트를 얻습니다. `CreateSwapChainForHwnd`로 창과 백 버퍼를 연결하고, 셰이더와 정점 버퍼를 한 번 만듭니다. |
| `Vertex`와 `elements` | 정점 하나에 위치 두 값과 RGB 세 값이 들어갑니다. 4바이트짜리 실수 5개라서 다음 정점은 20바이트 뒤에 있습니다. 위치는 0바이트, 색은 8바이트부터 읽습니다. |
| `triangle.hlsl`의 `VertexInput` | `POSITION`과 `COLOR0`으로 입력 레이아웃의 두 항목을 받습니다. `VSMain`은 위치에 z = 0, w = 1을 넣고 색을 넘깁니다. 래스터라이저가 색을 보간하면 `PSMain`이 그 색을 출력합니다. |
| `draw` | 출력 대상과 입력 버퍼를 연결하고 정점 및 픽셀 셰이더를 지정합니다. `Draw(3, 0)`은 0번째부터 정점 3개를 읽습니다. `Present`로 그린 화면을 표시합니다. |
| `resize` | 창 크기가 바뀌면 기존 백 버퍼와 연결된 뷰를 해제합니다. 크기를 바꾼 뒤에는 새 뷰와 뷰포트를 설정합니다. [ResizeBuffers의 참조 해제 조건](https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nf-dxgi-idxgiswapchain-resizebuffers) |

## 3. 색을 바꾸고 컴파일 오류 고치기

[HS00 · HLSL 진입점과 입력 레이아웃](https://hcds-optix-lab.aister.chatgpt.site/programming.html#HS00) · [실습과 해설](../Practice.md#hs00)

창을 닫고 `triangle.hlsl`의 `PSMain`에서 `return float4(pixel.color, 1.0);`을 `return float4(1.0, 0.5, 0.0, 1.0);`으로 바꿉니다. 저장 후 실행 명령만 다시 입력합니다. 삼각형 전체가 주황색이면 픽셀 셰이더가 색을 결정하는 지점을 찾은 것입니다.

이제 같은 줄을 `return float4(pixel.colorr, 1.0);`으로 바꿔 저장한 뒤 PowerShell에서 다시 실행합니다. 컴파일러가 표시한 파일명과 줄 번호, `X3018: invalid subscript 'colorr'`을 확인합니다. 두 진입점이 같은 파일에 있어 첫 번째 컴파일부터 실패할 수도 있습니다. `VertexOutput`의 멤버 이름을 보고 `colorr`을 `color`로 고친 뒤 재실행하면 그라데이션이 돌아옵니다.

## 4. 중단점을 걸고 실행 흐름 확인하기

`build` 폴더에 생성된 `FirstD3D11.sln` 또는 `FirstD3D11.slnx`를 Visual Studio에서 엽니다. **Debug · x64** 구성에서 **Triangle**을 시작 프로젝트로 지정합니다. `main.cpp`의 `CreateBuffer`, `Draw(3, 0)`, `ResizeBuffers` 호출 줄에 F9로 중단점을 설정하고 F5로 실행합니다. 처음 두 곳을 지나면 `Draw` 중단점을 F9로 해제하고 계속 실행해 창 크기를 바꿔 보세요. `ResizeBuffers`에 멈출 때 정점 버퍼가 다시 만들어지지 않는 이유를 설명해 보세요.

- `D3D11CreateDevice failed`가 보이면 `dxdiag`의 디스플레이 탭에서 기능 수준 11_0 이상과 그래픽 드라이버를 확인합니다.
- `File:` 다음 경로에서 파일을 찾을 수 없다면 소스 폴더가 이동했는지 확인합니다. 이 실습은 편집 편의를 위해 소스 경로를 실행 파일에 기록합니다. 이동한 경우 새 빌드 폴더에서 다시 생성하고 빌드합니다.
- C++을 변경한 경우에는 창을 닫고 빌드부터 다시 합니다. HLSL 변경은 저장하고 다시 실행하면 됩니다.

**다음 수업**　DX00 뒤에는 [DirectX 01 · 첫 삼각형](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX01)을, 04강을 마치고 HS00을 들었다면 [HLSL 05 · UV와 법선](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05)을 여세요.
