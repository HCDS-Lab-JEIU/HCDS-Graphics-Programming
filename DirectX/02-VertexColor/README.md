# DirectX 02 · 정점 버퍼와 색 보간

[영상으로 따라 하기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX02) · [영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0) · [실습 목록](../../README.md)

**색 세 개로 어떻게 그라데이션이 생길까요?** 위치 두 값과 색 세 값을 묶어 정점 버퍼로 보내고, 입력 레이아웃으로 각 값의 위치를 알려 줍니다.

| [시작 코드](Start/main.cpp) | [완성 코드](Solution/main.cpp) | [도전 과제 풀이](Challenge/main.cpp) |
|---|---|---|
| ![버퍼 연결 전](Reference/Start.png) | ![세 정점의 색이 섞인 삼각형](Reference/Solution.png) | ![맨 위 정점을 흰색으로 바꾼 결과](Reference/Challenge.png) |

## 프로젝트 열기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상을 준비하세요. 저장소 전체를 내려받고 `DirectX/02-VertexColor` 폴더에서 PowerShell을 엽니다.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp)를 고치세요. 저장 후 마지막 두 명령을 다시 실행합니다. 영상처럼 창 대신 픽셀을 저장하려면 실행 명령 끝에 `--capture frame.ppm`을 붙이세요. 같은 이름의 파일이 있으면 덮어씁니다.

## 1. 배열과 버퍼

`vertices`의 한 줄은 정점 하나입니다. 실습에서는 `float`가 4바이트이므로 한 정점의 크기는 20바이트, 정점 세 개의 크기는 60바이트입니다.

| 항목 | 정점 안에서 시작하는 바이트 | 값의 개수 | 형식 |
|---|---:|---:|---|
| POSITION | 0 | x, y 두 개 | `DXGI_FORMAT_R32G32_FLOAT` |
| COLOR | 8 | r, g, b 세 개 | `DXGI_FORMAT_R32G32B32_FLOAT` |

`TODO 1`에서 `desc.ByteWidth = sizeof(vertices);`와 `desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;`를 지정합니다. `D3D11_SUBRESOURCE_DATA data{};`를 만들고 `data.pSysMem = vertices;`로 배열을 넘깁니다. `TODO 2`에서는 다음과 같이 장치에 버퍼 생성을 요청하세요.

~~~cpp
lab::check(device->CreateBuffer(
    &desc, &data, &buffer), "vertex buffer");
~~~

## 2. 입력 레이아웃

`TODO 3`에서 표대로 `D3D11_INPUT_ELEMENT_DESC fields[]`에 두 항목을 만듭니다. 둘 다 슬롯 0이며 정점마다 한 번씩 읽습니다.

~~~cpp
D3D11_INPUT_ELEMENT_DESC fields[] = {
    {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT,
     0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
    {"COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT,
     0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0}
};
~~~

`TODO 4`에서는 `device->CreateInputLayout`에 두 항목과 `vs`의 바이트코드를 전달합니다. `context->IASetInputLayout(layout.Get());`으로 연결하세요. [완성 코드](Solution/main.cpp)에서 호출 인수와 순서를 확인할 수 있습니다.

## 3. 버퍼 연결과 색 확인

`TODO 5`를 다음으로 채웁니다. `stride`는 다음 정점까지 이동할 거리입니다. 버퍼 시작점에서 첫 정점까지 건너뛸 바이트 수인 `offset`은 0입니다.

~~~cpp
UINT stride = 5 * sizeof(float);
UINT offset = 0;
context->IASetVertexBuffers(
    0, 1, buffer.GetAddressOf(), &stride, &offset);
context->Draw(3, 0);
~~~

정점 셰이더는 정점 색을 전달합니다. 삼각형 안쪽에서는 세 색이 위치에 따라 보간됩니다. 모든 정점의 클립 좌표 w가 1이므로 무게중심에서는 세 색의 비중이 각각 1/3입니다.

## 오류 재현과 도전 과제

1. COLOR 시작 위치를 8에서 0으로 바꿔 보세요. 위치는 정상인데 색이 다릅니다. RGB 대신 `x, y, r`을 읽었기 때문입니다. 8로 복구하세요.
2. 윗점의 RGB만 `1, 1, 1`로 바꾸세요. 배열의 구조는 변하지 않으므로 레이아웃과 보폭은 그대로 둡니다.

## 결과 확인

좌측 위를 원점으로 한 960 × 540 이미지의 (480, 301)은 삼각형의 무게중심에 가깝습니다. RGB가 약 (85, 85, 85)이며 윗점을 흰색으로 바꾸면 약 (170, 170, 85)가 됩니다. 화면 중심인 (480, 270)과 구분해 주세요.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

위 검사는 `Solution`과 `Challenge`를 각각 960 × 540으로 렌더링해 주요 픽셀 값을 확인합니다. 수정 중인 `Start`는 위의 기준 이미지와 직접 비교하세요.

[공통 코드](../Common/lab.cpp)는 Direct3D 11 장치, 렌더 타깃, 윈도우와 캡처를 준비합니다. 하드웨어 장치를 생성하지 못하면 Windows의 소프트웨어 렌더러 WARP로 전환합니다. 실행할 때 `--warp`를 붙여 직접 선택할 수도 있습니다.

[이전 실습 · 첫 삼각형](../01-Triangle/) · [다음 실습 · 인덱스 버퍼](../03-IndexedCube/)
