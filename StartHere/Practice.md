# HCDS Lab · 그래픽스 준비편 실습지

[시작 안내](README.md)에서 기본 예제를 빌드한 뒤 진행하세요. 공통 실험을 마친 뒤 A 트랙은 2번과 4번, B 트랙은 3번과 5번을 풉니다. 실험마다 **예상 → 관찰 → 이유**를 한 줄씩 적고 아래 해설을 펼쳐 비교하세요. 다음 실험으로 넘어가기 전에 변경한 줄을 복원합니다.

## PC00

[공통 준비편 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#PC00) · [빌드 안내](Common/README.md)

### 1. 값 하나를 더 저장하면 정점은 얼마나 커질까?

[Common/main.cpp](Common/main.cpp)에서 배열의 마지막에 불투명도를 나타내는 `1.0f`를 추가합니다.

```cpp
float vertex[] = {0.0f, 0.7f, 1.0f, 0.46f, 0.42f, 1.0f};
```

1. `Common`에서 `cmake --open build`로 솔루션을 엽니다. Debug / x64를 선택합니다.
2. `std::cout` 줄에서 F9를 누른 뒤 F5로 실행합니다. 빌드 여부를 물으면 다시 빌드합니다.
3. `stride`를 확인하고 F5로 실행을 마칩니다. 같은 크기의 정점 세 개를 빈틈없이 붙이면 몇 바이트일까요?

<details>
<summary>정답과 이유</summary>

정점 한 개는 **24바이트**, 세 개는 **72바이트**입니다. 이 환경의 `float`는 4바이트입니다. `sizeof(vertex)`가 배열 전체의 크기를 읽으므로 원소가 여섯 개가 되면 6 × 4가 됩니다. 마지막 값을 빼고 다시 빌드하면 20바이트로 돌아옵니다.

</details>

## GL00

[OpenGL 준비편 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL00) · [빌드 안내](OpenGL/README.md)

### 2. 빨강을 높이면 삼각형 안쪽도 변할까?

[OpenGL/main.cpp](OpenGL/main.cpp)의 렌더 루프에서 `glClearColor`의 첫 인자만 `0.035f`에서 `0.55f`로 바꿉니다.

```cpp
glClearColor(0.55f, 0.055f, 0.105f, 1.0f);
```

1. 기존 창을 닫고 `OpenGL` 폴더에서 아래 명령을 실행합니다.
2. 창의 왼쪽 위 모서리와 삼각형 중심의 색을 원래 화면과 비교합니다. `glClear`와 `glDrawArrays`의 호출 순서를 확인합니다.

```powershell
cmake --build build --config Release --target Triangle
.\build\Release\Triangle.exe
```

<details>
<summary>정답과 이유</summary>

**배경만 붉어집니다.** `glClearColor`는 지울 때 쓸 색을 정하고 `glClear`가 색 버퍼를 채웁니다. 이어서 삼각형을 그리면 조각 셰이더가 삼각형 내부의 색을 덮어씁니다. 첫 인자를 복원한 뒤 다시 빌드합니다.

</details>

## DX00

[DirectX 준비편 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX00) · [빌드 안내](DirectX/README.md)

### 3. 창을 늘릴 때 정점 버퍼도 다시 만들까?

[DirectX/main.cpp](DirectX/main.cpp)를 열어 크기 변경과 자원 생성을 구분해 봅시다.

1. `DirectX` 폴더에서 `cmake --open build`를 실행합니다. Visual Studio에서 **Debug / x64**와 시작 프로젝트 **Triangle**을 선택합니다.
2. `device->CreateBuffer`와 `swapChain->ResizeBuffers` 호출 줄에 각각 F9로 중단점을 겁니다. F5로 시작하고 멈출 때마다 호출 이름을 적습니다.
3. F5로 계속 실행한 뒤 창의 오른쪽 테두리를 가로로 늘립니다. 다시 멈춘 함수와 삼각형의 폭, 세 꼭짓점의 색을 확인합니다. 여러 번 멈추면 해당 중단점을 F9로 해제하고 F5를 누릅니다.

<details>
<summary>정답과 이유</summary>

`CreateBuffer`는 초기화할 때 정점 데이터를 준비합니다. 이후 창 크기가 바뀌면 **`ResizeBuffers`에서 멈춥니다.** 기존 출력 뷰의 연결과 참조를 해제하고 백 버퍼 크기를 바꾼 뒤 새 출력 뷰와 뷰포트를 설정합니다. 정점 버퍼는 재사용합니다. 이 예제의 삼각형은 창을 따라 넓어지고 꼭짓점의 색은 그대로입니다.

</details>

## GS00

[GLSL 준비편 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GS00) · [빌드 안내](OpenGL/README.md)

### 4. GLSL 오류를 고치고 삼각형을 노랗게 바꾸기

[OpenGL/triangle.frag](OpenGL/triangle.frag)에서 `fragmentColor` 대입문 끝의 세미콜론 하나를 지웁니다.

1. 파일을 저장하고 `OpenGL`의 PowerShell에서 `.\build\Release\Triangle.exe`를 실행합니다. 첫 오류가 가리키는 위치와 바로 앞 줄을 읽습니다.
2. 다음 한 줄로 고친 뒤 저장하고 실행만 다시 합니다.

```glsl
fragmentColor = vec4(1.0, 0.85, 0.15, 1.0);
```

3. 삼각형 안쪽과 바깥쪽을 비교합니다. 원래의 그라데이션을 복원하려면 어떤 변수를 다시 써야 할까요?

<details>
<summary>정답과 이유</summary>

세미콜론 누락은 조각 셰이더의 **컴파일 단계**에서 발견됩니다. 드라이버가 다음 줄의 닫는 중괄호를 가리킬 수도 있습니다. 고정 색을 쓰면 내부가 노란색으로 통일됩니다. `fragmentColor = vec4(vertexColor, 1.0);`로 복구하면 정점 사이에서 보간된 색이 다시 나타납니다. [GLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05)에서는 색 대신 보간된 UV를 읽어 빨강과 초록에 넣습니다.

</details>

## HS00

[HLSL 준비편 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#HS00) · [빌드 안내](DirectX/README.md)

### 5. HLSL의 두 진입점과 오타 한 글자

[DirectX/triangle.hlsl](DirectX/triangle.hlsl)의 `PSMain`에서 `pixel.color`를 `pixel.colorr`로 고쳐 오류를 만듭니다.

1. 저장하고 `DirectX`의 PowerShell에서 `.\build\Release\Triangle.exe`를 실행합니다. 오류에 나온 멤버 이름과 `VertexOutput`의 선언을 대조합니다.
2. 반환문을 아래와 같이 바꾸고 저장한 뒤 다시 실행합니다.

```hlsl
return float4(1.0, 0.5, 0.0, 1.0);
```

3. [main.cpp](DirectX/main.cpp)에서 같은 파일에 지정한 두 진입점과 프로필을 찾습니다. 삼각형 전체에 같은 색이 나오는 단계는 어디일까요?

<details>
<summary>정답과 이유</summary>

`colorr`라는 멤버가 없어 **X3018**이 발생합니다. 같은 파일을 두 번 읽기 때문에 첫 컴파일에서 오류가 잡힐 수도 있습니다. `VSMain`은 `vs_5_0`, `PSMain`은 `ps_5_0`을 씁니다. 픽셀 단계에서 고정된 주황색을 반환하면 꼭짓점의 색이 화면에 반영되지 않습니다. `return float4(pixel.color, 1.0);`으로 복구합니다. [HLSL 05](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX05)에서는 `TEXCOORD0`을 통해 전달되는 UV 두 성분을 추적해 보세요.

</details>
