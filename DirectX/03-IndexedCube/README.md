# DirectX 03 · 인덱스 버퍼로 큐브 그리기

[영상으로 따라 하기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX03) · [영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0) · [실습 목록](../../README.md)

**큐브의 여섯 면을 그리려면 어떤 수를 그리기 명령에 넣어야 할까요?** 시작 코드는 앞면을 구성하는 인덱스 여섯 개만 연결합니다. 직접 버퍼를 만들고 모든 면을 그려 봅니다.

| [시작 코드](Start/main.cpp) | [완성 코드](Solution/main.cpp) | [도전 과제 풀이](Challenge/main.cpp) |
|---|---|---|
| ![앞면만 그린 상태](Reference/Start.png) | ![하늘색 앞면과 윗면, 오른쪽 면](Reference/Solution.png) | ![앞면 판정을 뒤집은 결과](Reference/Challenge.png) |

## 프로젝트 열기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상을 준비하세요. 저장소 전체를 내려받고 `DirectX/03-IndexedCube` 폴더에서 PowerShell을 엽니다.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp)를 고치세요. 저장 후 마지막 두 명령을 다시 실행합니다. 영상처럼 창 대신 픽셀을 저장하려면 실행 명령 끝에 `--capture frame.ppm`을 붙이세요. 같은 이름의 파일이 있으면 덮어씁니다.

## 1. 데이터 확인

[공통 장면](../../Shared/scene.h)의 `scene::cube`와 `scene::indices`를 여세요. 첫 여섯 인덱스는 `0, 1, 2, 0, 2, 3`입니다. 두 삼각형이 대각선의 양 끝 정점 0과 2를 공유합니다.

- 여덟 꼭짓점마다 색이 다른 세 면이 만납니다. 각 면에 네 개씩 총 24개의 정점을 썼습니다.
- 면 하나마다 삼각형 두 개, 총 열두 개입니다.
- 삼각형마다 인덱스 세 개, 총 36개입니다. 인덱스 한 개가 2바이트이므로 72바이트입니다.

## 2. 인덱스 버퍼 생성

`lab::cube`는 정점, 셰이더와 카메라 변환을 준비합니다. 그 아래에 있는 래스터라이저 설정은 유지하고, `lab::bindIndices(frame, 6);`부터 마지막 그리기 명령까지 다음 코드로 교체합니다.

~~~cpp
D3D11_BUFFER_DESC desc{};
desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
desc.ByteWidth = sizeof(scene::indices);
D3D11_SUBRESOURCE_DATA data{};
data.pSysMem = scene::indices;
ComPtr<ID3D11Buffer> indices;
lab::check(device->CreateBuffer(
    &desc, &data, &indices), "index buffer");

context->IASetIndexBuffer(
    indices.Get(), DXGI_FORMAT_R16_UINT, 0);
context->DrawIndexed(36, 0, 0);
~~~

`IASetIndexBuffer`의 형식은 배열의 `std::uint16_t`와 일치해야 합니다. 마지막 0은 버퍼에서 건너뛸 바이트 수입니다. `DrawIndexed`의 세 인자는 순서대로 인덱스 수, 시작 인덱스, 정점 번호에 더할 기본값입니다.

## 3. 오류 재현

`DrawIndexed(12, 0, 0)`으로 줄인 뒤 다시 실행합니다. 인덱스 12개로는 삼각형 네 개만 만들 수 있습니다. 이 배열에서는 앞면과 오른쪽 면까지 그려지고 윗면이 사라집니다. 첫 인수를 36으로 복원하세요.

## 도전 과제

`D3D11_CULL_BACK`을 유지한 채 `raster.FrontCounterClockwise`를 `TRUE`에서 `FALSE`로 변경합니다. 같은 시점과 인덱스 데이터로 렌더링했는데도 보이는 색이 달라집니다. 어느 방향의 삼각형을 앞면으로 판단할지 바꿨기 때문입니다.

## 결과 확인

완성 이미지 중앙은 하늘색이고 오른쪽은 짙은 파란색입니다. 도전 이미지 중앙은 자주색입니다. 여섯 면을 모두 그리도록 요청해도 뒤쪽 면은 컬링되므로 한 시점에서 전부 보이지 않습니다.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

위 검사는 `Solution`과 `Challenge`를 각각 960 × 540으로 렌더링해 주요 픽셀 값을 확인합니다. 수정 중인 `Start`는 위의 기준 이미지와 직접 비교하세요.

[공통 코드](../Common/lab.cpp)는 Direct3D 11 장치, 렌더 타깃, 윈도우와 캡처를 준비합니다. 하드웨어 장치를 생성하지 못하면 Windows의 소프트웨어 렌더러 WARP로 전환합니다. 실행할 때 `--warp`를 붙여 직접 선택할 수도 있습니다.

[공통 장면 해설](../../Shared/README.md) · [이전 실습 · 정점 색](../02-VertexColor/) · [다음 실습 · 깊이 검사](../04-DepthRoom/)
