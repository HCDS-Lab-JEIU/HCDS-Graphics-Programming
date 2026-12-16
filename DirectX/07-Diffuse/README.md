# DirectX 07 · 법선 변환과 확산 조명

[실습 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX07) · [1080p 영상과 한글 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [같은 실험을 GLSL로 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL07) · [전체 실습](../../README.md)

**같은 물체를 늘렸을 뿐인데 왜 옆면이 지나치게 어두워질까요?** 노란 상자의 옆면에 집중해 법선과 빛 방향이 만드는 각도를 비교합니다.

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![물체마다 한 가지 색만 사용한 방](Reference/Start.png) | ![역전치 행렬로 구한 밝기](Reference/Solution.png) | ![모델 행렬로 왜곡된 법선](Reference/Bug.png) | ![오른쪽에서 비춘 조명](Reference/Challenge.png) |

## 시작하기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK와 CMake 3.20 이상이 필요합니다. 저장소 전체를 내려받고 `DirectX/07-Diffuse`에서 PowerShell을 여세요.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc로 창을 닫고 [Start/main.cpp](Start/main.cpp) 안의 HLSL 문자열을 수정합니다. 저장한 뒤 마지막 두 명령을 반복하세요. [공통 코드](../ShaderCommon/room.cpp)는 입력 구조체와 상수 버퍼 선언을 문자열 앞에 붙여 실행 시점에 셰이더를 컴파일합니다. 문법 오류가 나면 터미널의 HLSL 컴파일 메시지를 확인하세요.

시작 화면은 각 물체의 모든 면을 한 가지 색으로 그립니다. 노란 상자의 앞면과 옆면에서 색이 같아 어디에서 꺾이는지 구별하기 어렵습니다.

## 1. 법선을 월드 공간으로 옮기기

[장면 코드](../ShaderCommon/room.cpp)의 7강에서만 노란 상자를 Y축으로 −0.60라디안 회전한 뒤 월드 축 기준으로 (0.96, 0.83, 0.42)만큼 늘이거나 줄입니다. 이 순서에서는 비스듬한 면의 법선이 축마다 다르게 변합니다.

정점 셰이더에서 법선을 그대로 복사하는 줄을 다음 코드로 교체하세요. CPU가 물체마다 모델 행렬의 역전치를 계산해 상수 버퍼에 담습니다. 이동 성분은 빼고 3×3 부분만 사용합니다.

~~~hlsl
o.normal = mul((float3x3)normalMatrix, i.normal);
~~~

이유를 식으로 확인해 보세요. 원래 법선 n과 접선 t가 수직이면 nᵀt = 0입니다. 가역 선형변환 M으로 접선이 Mt가 될 때 변환된 법선 (M⁻¹)ᵀn을 내적하면 nᵀM⁻¹Mt = nᵀt = 0입니다. 이 성질은 법선을 정규화한 뒤에도 유지됩니다.

## 2. 내적으로 밝기 정하기

픽셀 셰이더의 반환 줄 대신 아래 코드를 넣습니다. 5번 흰 패널은 별도로 고정합니다. L은 표면에서 광원을 향한 월드 방향입니다.

~~~hlsl
if (objectId == 5) return float4(1, 1, 1, 1);
float3 N = normalize(i.normal);
float3 L = normalize(float3(-0.6, 0.8, 1.0));
float diffuse = max(dot(N, L), 0.0);
float3 rgb = tint.rgb * (0.18 + 0.82 * diffuse);
return float4(rgb, 1);
~~~

두 단위 벡터의 내적은 끼인각의 코사인입니다. 빛이 면을 등지면 기여도가 0이 되도록 음수를 잘라냅니다. 0.18은 어두운 면도 관찰하기 위해 둔 고정 밝기이며 간접광을 계산한 값은 아닙니다. 시작 화면의 물체 색인 `tint.rgb`에 직접 계산한 밝기를 곱합니다.

## 3. 법선 오류 재현

정점 셰이더에서 `normalMatrix`만 `model`로 바꿉니다. 픽셀 셰이더에 정규화가 남아 있어도 잘못된 **방향**은 복구되지 않습니다. 화면 왼쪽 위를 원점으로 (490, 359)의 노란 상자 오른쪽 면을 보면 RGB가 약 (123, 92, 18)에서 (46, 34, 7)로 줄어듭니다.

## 도전 과제 · 광원 방향 바꾸기

역전치를 복구하고 L의 x 성분을 −0.6에서 +0.6으로 바꿔 보세요. 같은 위치의 RGB가 약 (218, 164, 33)이 됩니다. 카메라와 물체를 그대로 둬도 왼쪽 벽과 오른쪽 벽의 밝기 관계가 바뀌는 이유를 설명해 보세요.

[이전 실습 · 텍스처와 밉맵](../06-Texture/) · [다음 실습 · 선형 색과 sRGB](../08-LinearColor/)

## 실행 결과 확인

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

마지막 명령은 현재 코드를 960×540으로 실행해 `frame.ppm`에 저장합니다. 같은 이름의 파일이 있으면 덮어씁니다. CTest는 `Solution`, `Bug`, `Challenge`의 주요 픽셀을 검사합니다. `Bug`는 의도한 오류가 보이면 통과합니다. 직접 수정한 `Start`는 위의 기준 이미지와 비교하세요. 소프트웨어 렌더러와 대조하려면 실행 명령에 `--warp`를 추가합니다.

[04강의 방 장면](../04-DepthRoom/) · [공통 장면 데이터](../../Shared/scene.h) · [이론 02 카메라와 색](https://hcds-optix-lab.aister.chatgpt.site/courses.html#02)
