# GLSL 08 · 선형 색과 sRGB

[강의 영상](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL08) · [같은 주제의 HLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX08) · [1080p 영상과 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [실습 목록](../../README.md)

**선형 밝기 0.18을 8비트 화면에 표시하면 46, 118, 181 중 어떤 값이 나와야 할까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![변환 전의 어두운 뒷벽](Reference/Start.png) | ![한 번 변환한 회색 표본](Reference/Solution.png) | ![두 번 변환한 밝은 방](Reference/Bug.png) | ![선형 밝기 0.5인 뒷벽](Reference/Challenge.png) |

## 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상, OpenGL 3.3 Core 드라이버를 준비하세요. 저장소 전체를 내려받은 뒤 최상위 폴더에서 PowerShell을 엽니다.

~~~powershell
cd OpenGL/08-LinearColor
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc 키로 창을 닫습니다. [Start/main.cpp](Start/main.cpp)를 수정하고 저장한 뒤 마지막 두 명령을 반복하세요. GLSL은 C++ 문자열에 들어 있으므로 다시 빌드해야 실행 파일에 반영됩니다. 셰이더는 프로그램을 실행할 때 그래픽 드라이버가 컴파일합니다.

## 1. 회색 표본 정하기

04강의 방에서 물체 번호 0인 뒷벽의 RGB를 모두 0.18로 고정합니다. 다른 물체는 원래의 면 색과 물체 색을 곱한 `base`를 이 실습의 선형 입력으로 사용합니다. 화면에 표시할 색은 조명 계산을 선형 공간에서 마친 뒤 한 번만 sRGB로 변환합니다.

시작 코드는 선형값을 그대로 내보냅니다. 뒷벽의 8비트 값은 `round(0.18 × 255) = 46`입니다. 화면에 표시할 sRGB 코드값을 얻으려면 변환이 한 단계 더 필요합니다.

## 2. 채널별 sRGB 인코딩

[표준 변환식](https://www.w3.org/TR/css-color-4/#color-conversion-code)을 이번 실습의 0~1 구간에 적용합니다. 매우 어두운 값에서는 직선을 쓰고, 그 위에서는 거듭제곱 식을 사용합니다. 프래그먼트 셰이더의 `shade` 앞에 두 함수를 작성하세요.

~~~glsl
float encode(float x) {
    if (x <= 0.0031308) return 12.92 * x;
    return 1.055 * pow(x, 1.0 / 2.4) - 0.055;
}

vec3 srgb(vec3 v) {
    return vec3(encode(v.r), encode(v.g), encode(v.b));
}
~~~

`shade`의 마지막 줄을 `return srgb(linear);`로 바꾸세요. 0.18은 약 0.4614가 되어 각 채널에 약 118이 기록됩니다. [공통 코드](../ShaderCommon/room.cpp)는 `GL_FRAMEBUFFER_SRGB`를 꺼서 셰이더가 직접 변환합니다. 다른 프로그램에서 자동 변환을 선택할 경우 sRGB 형식의 색 버퍼에 해당 기능을 켜고 셰이더는 선형값을 출력하세요.

## 3. 오류 재현과 복구

`return srgb(srgb(linear));`로 바꾸면 이미 변환한 값을 다시 선형 입력으로 취급합니다. 회색이 훨씬 밝아집니다. 중복 호출을 하나 지운 뒤 실행하세요.

## 4. 도전 과제

회색 표본을 0.50으로 바꾸세요. 표면과 광원의 다른 값은 그대로 둡니다. RGB 세 채널이 같은 숫자인지 확인하고 그 숫자가 왜 128과 다른지 설명해 보세요.

| 상태 | 뒷벽의 선형 입력 | 출력 변환 횟수 | 뒷벽의 8비트 RGB |
|---|---:|---:|---|
| 시작 | 0.18 | 0 | (46, 46, 46) |
| 완성 | 0.18 | 1 | (118, 118, 118) |
| 오류 | 0.18 | 2 | (181, 181, 181) |
| 도전 | 0.50 | 1 | (188, 188, 188) |

측정할 때는 무손실 캡처의 왼쪽 위에서 오른쪽으로 300, 아래로 240 이동한 픽셀을 쓰세요. 영상 압축이나 화면 색 관리에 따라 재생 화면의 RGB와 원본 픽셀은 다를 수 있습니다.

## 결과 검증

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

[자동 검사](CheckFrame.cmake)는 완성·오류·도전 예제가 각각 의도한 화면을 출력하는지 검사합니다. 편집한 Start의 결과는 960×540 해상도의 `frame.ppm`을 [기준 화면](Reference)과 비교해 확인하세요.

[방과 카메라](../../Shared/scene.h) · [GLSL 입력과 출력](../ShaderCommon/room.cpp) · [창과 캡처](../Common/lab.cpp)
