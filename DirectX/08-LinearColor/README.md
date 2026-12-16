# DirectX 08 · 선형 공간과 sRGB 출력

[실습 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX08) · [1080p 영상과 한글 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [같은 실험을 GLSL로 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL08) · [전체 실습](../../README.md)

**선형 밝기 0.18은 8비트 이미지에 몇으로 저장해야 할까요?** 뒷벽 전체를 회색 표본으로 바꾸고, 출력 변환을 생략하거나 한 번 더 적용했을 때의 차이를 측정합니다.

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![선형 0.18을 그대로 저장한 벽](Reference/Start.png) | ![sRGB 변환을 한 번 거친 벽](Reference/Solution.png) | ![sRGB 변환을 두 번 거친 벽](Reference/Bug.png) | ![선형 0.50으로 바꾼 벽](Reference/Challenge.png) |

## 시작하기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상이 필요합니다. 저장소 전체를 내려받고 `DirectX/08-LinearColor`에서 PowerShell을 여세요.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp) 안의 HLSL 문자열을 수정합니다. 저장한 뒤 마지막 두 명령을 반복하세요. [공통 코드](../ShaderCommon/room.cpp)는 입력 구조체와 상수 버퍼 선언을 문자열 앞에 붙여 실행 시점에 셰이더를 컴파일합니다. 문법 오류가 나면 터미널의 HLSL 컴파일 메시지를 확인하세요.

## 1. 계산하는 값과 저장하는 값

04강의 카메라와 물체 배치를 그대로 사용합니다. 비교를 위해 면별 밝기와 물체 색을 곱한 `i.color`를 이미 조명 계산을 마친 선형 색으로 가정합니다. 0번 뒷벽만 `rgb = 0.18;`로 바꿉니다.

[공통 렌더러](../Common/lab.cpp)의 출력 형식은 `DXGI_FORMAT_R8G8B8A8_UNORM`입니다. 이 형식은 sRGB 변환을 자동으로 적용하지 않습니다. 선형값 0.18을 그대로 쓰면 반올림한 0.18 × 255 ≈ 46이 저장됩니다.

## 2. 픽셀 셰이더 끝에서 한 번만 변환

HLSL 문자열 안에서 `main` 위에 아래 두 함수를 넣습니다. 이 예제는 8비트 출력용이므로 먼저 `saturate`로 각 성분을 [0, 1]로 제한합니다. 어두운 쪽은 직선, 나머지는 거듭제곱 곡선을 씁니다.

~~~hlsl
float toSRGB(float x) {
    x = saturate(x);
    if (x <= 0.0031308) return 12.92 * x;
    return 1.055 * pow(x, 1.0 / 2.4) - 0.055;
}

float3 encode(float3 c) {
    return float3(toSRGB(c.r), toSRGB(c.g), toSRGB(c.b));
}
~~~

`main`의 마지막 줄을 `return float4(encode(rgb), 1);`로 바꾸세요. RGB에만 변환을 적용합니다. 선형 0.18은 약 0.4614가 되므로 8비트로는 약 118이 됩니다.

## 3. 두 번 변환한 경우 찾기

`encode(encode(rgb))`로 바꿔 실행하세요. 이미 인코딩한 값을 선형값처럼 한 번 더 변환하면 중간 밝기가 지나치게 밝아집니다. 자동 변환되는 `_SRGB` 렌더 타깃 뷰를 쓸 때는 셰이더에서 선형 RGB를 그대로 출력해야 합니다.

| 단계 | 선형 입력 | sRGB 인코딩 횟수 | 뒷벽의 8비트 R, G, B |
|---|---|---|---|
| 시작 | 0.18 | 0 | 46, 46, 46 |
| 완성 | 0.18 | 1 | 118, 118, 118 |
| 오류 | 0.18 | 2 | 181, 181, 181 |
| 도전 | 0.50 | 1 | 188, 188, 188 |

실행 파일로 저장한 PPM 이미지의 좌측 위를 원점으로 (480, 160)을 읽으세요. 영상의 픽셀은 압축 과정에서 값이 달라질 수 있습니다.

## 도전 과제 · 절반의 빛

변환을 한 번으로 복구하고 뒷벽의 선형값을 `0.50`으로 바꿉니다. 128을 예상했다면 먼저 위 함수에 0.5를 대입하세요. 빛의 양을 절반으로 줄이는 계산과 인코딩한 숫자를 절반으로 줄이는 계산이 왜 다른지 설명해 보세요.

[이전 실습 · 확산 조명](../07-Diffuse/) · [셰이더 과정 시작으로](../05-UVNormal/)

## 실행 결과 확인

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

마지막 명령은 현재 코드를 960×540으로 실행해 `frame.ppm`에 저장합니다. 같은 이름의 파일이 있으면 덮어씁니다. CTest는 `Solution`, `Bug`, `Challenge`의 주요 픽셀을 검사합니다. `Bug`는 의도한 오류가 보이면 통과합니다. 직접 수정한 `Start`는 위의 기준 이미지와 비교하세요. 소프트웨어 렌더러와 대조하려면 실행 명령에 `--warp`를 추가합니다.

[04강의 방 장면](../04-DepthRoom/) · [공통 장면 데이터](../../Shared/scene.h) · [이론 02 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02)
