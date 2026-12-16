# DirectX 06 · 바닥 텍스처와 밉맵

[실습 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX06) · [1080p 영상과 한글 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [같은 실험을 GLSL로 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL06) · [전체 실습](../../README.md)

**바닥의 먼 쪽에서 체크무늬가 왜 일그러질까요?** 같은 이미지와 같은 UV를 유지하고, 한 픽셀에 여러 텍셀이 걸릴 때 색을 읽는 방법을 바꿉니다.

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![단색 바닥](Reference/Start.png) | ![삼선형 필터로 읽은 바닥](Reference/Solution.png) | ![첫 밉 레벨만 점 샘플링](Reference/Bug.png) | ![반복 횟수를 줄인 바닥](Reference/Challenge.png) |

## 시작하기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상이 필요합니다. 저장소 전체를 내려받고 `DirectX/06-Texture`에서 PowerShell을 여세요.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp) 안의 HLSL 문자열을 수정합니다. 저장한 뒤 마지막 두 명령을 반복하세요. [공통 코드](../ShaderCommon/room.cpp)는 입력 구조체와 상수 버퍼 선언을 문자열 앞에 붙여 실행 시점에 셰이더를 컴파일합니다. 문법 오류가 나면 터미널의 HLSL 컴파일 메시지를 확인하세요.

## 1. 텍스처와 샘플러 연결

[공통 함수](../ShaderCommon/room.cpp) `shader::checker`는 128×128 이미지에 밝은 칸과 어두운 칸을 2×2로 배치합니다. `MipLevels = 0`으로 128, 64, …, 1 크기의 8개 레벨을 할당하고 첫 레벨을 채운 뒤 `GenerateMips`로 나머지를 만듭니다. `PSSetShaderResources`는 이미지 뷰를 t0에, `PSSetSamplers`는 읽기 규칙을 s0에 연결합니다.

`draw`의 TODO를 다음 C++ 코드로 교체해 공통 함수를 호출하세요. `MaxLOD`를 기본값 0에 두면 밉 체인을 만들어도 레벨 0만 선택됩니다.

~~~cpp
D3D11_SAMPLER_DESC sampler{};
sampler.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
sampler.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
sampler.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
sampler.MaxLOD = D3D11_FLOAT32_MAX;
shader::checker(frame, sampler);
~~~

## 2. 바닥만 골라 반복하기

픽셀 셰이더 문자열 안의 코드를 아래처럼 바꾸세요. `objectId`는 방의 물체 순서입니다. 1번 바닥을 제외한 물체는 원래 색을 반환합니다.

~~~hlsl
Texture2D tiles : register(t0);
SamplerState wrap : register(s0);

float4 main(Varying i) : SV_Target {
    if (objectId != 1) return float4(i.color, 1);
    float2 uv = i.uv * float2(48, 32);
    return tiles.Sample(wrap, uv);
}
~~~

U축으로 이미지 48장, V축으로 32장이 반복됩니다. 한 장이 2×2칸이므로 전체 바닥의 윗면에는 96×64칸이 놓입니다. `Sample`은 화면에서 UV가 변하는 정도를 이용해 밉 레벨을 정합니다. 삼선형 필터는 이웃한 두 레벨에서 각각 양선형 보간한 뒤 그 사이를 다시 보간합니다.

## 3. 깜박임과 줄무늬의 원인 찾기

`Filter`를 `D3D11_FILTER_MIN_MAG_MIP_POINT`로, `MaxLOD`를 `0.0f`로 바꿔 보세요. 원본 레벨에서 텍셀 하나만 고르면 먼 쪽의 촘촘한 무늬가 거칠게 보입니다. 창의 너비를 조금씩 바꾸며 패턴이 얼마나 안정적으로 유지되는지 비교하세요.

좌측 위를 원점으로 바닥의 (220, 442)을 읽으면 완성 화면의 RGB는 약 (148, 162, 182), 오류 화면은 (230, 237, 246)입니다. 기기별 밉 선택과 보간 정밀도에 따라 수치가 조금 달라질 수 있습니다.

## 도전 과제 · 타일 한 변을 두 배로 키우기

삼선형 필터와 원래 `MaxLOD`를 복구하세요. 텍스처 파일과 카메라는 그대로 두고 반복 수만 `float2(24, 16)`으로 줄입니다. 맨 앞줄에 보이는 칸의 너비가 어떻게 바뀌었나요?

[이전 실습 · UV와 법선](../05-UVNormal/) · [다음 실습 · 확산 조명](../07-Diffuse/)

## 실행 결과 확인

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

마지막 명령은 현재 코드를 960×540으로 실행해 `frame.ppm`에 저장합니다. 같은 이름의 파일이 있으면 덮어씁니다. CTest는 `Solution`, `Bug`, `Challenge`의 주요 픽셀을 검사합니다. `Bug`는 의도한 오류가 보이면 통과합니다. 직접 수정한 `Start`는 위의 기준 이미지와 비교하세요. 소프트웨어 렌더러와 대조하려면 실행 명령에 `--warp`를 추가합니다.

[04강의 방 장면](../04-DepthRoom/) · [공통 장면 데이터](../../Shared/scene.h) · [이론 02 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02)
