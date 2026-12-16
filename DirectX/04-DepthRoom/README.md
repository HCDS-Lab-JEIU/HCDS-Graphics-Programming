# DirectX 04 · 상수 버퍼와 깊이 검사

[영상으로 따라 하기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX04) · [영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/api-v1.0) · [실습 목록](../../README.md)

**어느 상자를 먼저 그려도 앞에 있는 상자가 보여야 하지 않을까요?** 같은 큐브를 여러 번 배치해 방을 만들고, 물체를 그리는 순서와 깊이 검사의 효과를 따로 살펴봅니다.

| [시작 코드](Start/main.cpp) | [완성 코드](Solution/main.cpp) | [도전 과제 풀이](Challenge/main.cpp) |
|---|---|---|
| ![뒤의 파란 상자가 겹친 부분을 덮는 오류](Reference/Start.png) | ![앞쪽의 노란 상자가 보이는 방](Reference/Solution.png) | ![그리기 순서를 바꿔도 유지되는 방](Reference/Challenge.png) |

## 프로젝트 열기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상을 준비하세요. 저장소 전체를 내려받고 `DirectX/04-DepthRoom` 폴더에서 PowerShell을 엽니다.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp)를 고치세요. 저장 후 마지막 두 명령을 다시 실행합니다. 영상처럼 창 대신 픽셀을 저장하려면 실행 명령 끝에 `--capture frame.ppm`을 붙이세요. 같은 이름의 파일이 있으면 덮어씁니다.

## 1. 가림 오류 재현

[공통 장면](../../Shared/scene.h)의 `room()`은 벽과 바닥 등을 그린 뒤 가까운 노란 상자를 먼저, 먼 파란 상자를 나중에 그립니다. 시작 코드에서는 깊이 검사를 꺼 두었습니다. 겹치는 영역에서 마지막에 그린 파란 상자가 앞의 노란 상자를 덮습니다.

## 2. 깊이 설정

`depth.DepthEnable`을 `TRUE`로 변경하세요. 두 상자가 겹치는 부분에서 어떤 색이 남는지 다시 실행해 확인합니다.

~~~cpp
depth.DepthEnable = TRUE;
depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
depth.DepthFunc = D3D11_COMPARISON_LESS;
~~~

[공통 코드](../Common/lab.cpp)는 프레임을 시작할 때 깊이 버퍼를 1로 지웁니다. 위 설정에서는 저장된 깊이보다 작은 깊이의 픽셀만 통과하고, 새 깊이를 기록합니다. `OMSetDepthStencilState`가 이 상태를 출력 병합 단계에 연결합니다.

## 3. 상수 버퍼로 변환 전달

`lab::previewRoom(frame);`을 아래 코드로 교체합니다. [geometry.h](../Common/geometry.h)의 `Constants`는 4×4 행렬 64바이트와 색 16바이트로 구성됩니다. 정점 셰이더의 `register(b0)`와 맞춰 슬롯 0에 연결합니다.

~~~cpp
D3D11_BUFFER_DESC desc{};
desc.ByteWidth = sizeof(lab::Constants);
desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
ComPtr<ID3D11Buffer> buffer;
lab::check(device->CreateBuffer(
    &desc, nullptr, &buffer), "constant buffer");
context->VSSetConstantBuffers(
    0, 1, buffer.GetAddressOf());
~~~

이어서 물체마다 행렬과 색을 갱신한 뒤 큐브 인덱스 36개로 그립니다.

~~~cpp
const bool reverse = false;
auto view = scene::view();
auto proj = scene::projection(frame.aspect, true);
for (const auto& obj : scene::room(reverse)) {
    auto mvp = proj * view * obj.model;
    lab::Constants values(mvp, obj.tint);
    context->UpdateSubresource(
        buffer.Get(), 0, nullptr, &values, 0, 0);
    context->DrawIndexed(36, 0, 0);
}
~~~

이 예제는 열벡터를 사용합니다. 모델 행렬로 공간에 배치하고, 뷰 행렬로 카메라 좌표로 바꾼 뒤, 투영 행렬로 클립 좌표를 구합니다. `projection`의 두 번째 인수 `true`는 Direct3D의 0~1 정규화 깊이 범위에 맞춘 투영을 선택합니다. HLSL에서는 `mul(mvp, float4(pos, 1))`로 적용합니다.

## 도전 과제

깊이 검사를 유지하고 `reverse = true`로 바꿉니다. 이 장면은 불투명한 물체로 이루어져 있어 그리기 순서를 뒤집어도 동일한 가림 관계를 얻습니다. 이어서 깊이 검사를 끄고 어느 물체가 사라지는지 확인하세요. 시점도 실험하려면 순서와 깊이 설정을 복구한 뒤 `scene::view(1.4f)`를 사용해 보세요.

## 결과 확인

좌측 위를 원점으로 한 960 × 540 이미지에서 (480, 301)을 확인하세요. 시작 코드는 파란색에 가까운 (23, 102, 189), 완성 코드와 도전 코드는 노란색에 가까운 (255, 191, 38)입니다. 두 색은 이 장면의 고정된 면별 밝기와 물체 색에서 나옵니다.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

위 검사는 `Solution`과 `Challenge`를 각각 960 × 540으로 렌더링해 주요 픽셀 값을 확인합니다. 수정 중인 `Start`는 위의 기준 이미지와 직접 비교하세요.

[공통 코드](../Common/lab.cpp)는 Direct3D 11 장치, 렌더 타깃, 윈도우와 캡처를 준비합니다. 하드웨어 장치를 생성하지 못하면 Windows의 소프트웨어 렌더러 WARP로 전환합니다. 실행할 때 `--warp`를 붙여 직접 선택할 수도 있습니다.

[공통 장면 해설](../../Shared/README.md) · [이전 실습 · 인덱스 버퍼](../03-IndexedCube/) · [이론 02 · 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02)
