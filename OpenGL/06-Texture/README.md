# GLSL 06 · 텍스처와 밉맵

[강의 영상](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL06) · [같은 주제의 HLSL](https://hcds-optix-lab.aister.chatgpt.site/programming.html#DX06) · [1080p 영상과 자막](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/shaders-v1.0) · [실습 목록](../../README.md)

**바닥 끝의 작은 체크무늬가 어긋날 때 더 작은 이미지를 쓰면 어떻게 될까요?**

| [시작](Start/main.cpp) | [완성](Solution/main.cpp) | [오류 재현](Bug/main.cpp) | [도전 풀이](Challenge/main.cpp) |
|---|---|---|---|
| ![단색 바닥](Reference/Start.png) | ![삼선형 필터링한 바닥](Reference/Solution.png) | ![점 샘플링한 바닥](Reference/Bug.png) | ![체크무늬가 커진 바닥](Reference/Challenge.png) |

## 첫 실행

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발**, Windows SDK, CMake 3.20 이상, OpenGL 3.3 Core 드라이버를 준비하세요. 저장소 전체를 내려받은 뒤 최상위 폴더에서 PowerShell을 엽니다.

~~~powershell
cd OpenGL/06-Texture
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

Esc 키로 창을 닫습니다. [Start/main.cpp](Start/main.cpp)를 수정하고 저장한 뒤 마지막 두 명령을 반복하세요. GLSL은 C++ 문자열에 들어 있으므로 다시 빌드해야 실행 파일에 반영됩니다. 셰이더는 프로그램을 실행할 때 그래픽 드라이버가 컴파일합니다.

## 1. 반복할 무늬 준비하기

처음에는 바닥이 단색입니다. [공통 코드](../ShaderCommon/room.cpp)의 `uploadChecker`는 회백색과 남색이 두 칸씩 교차하는 128×128 RGBA8 텍스처를 만들어 텍스처 유닛 0에 올립니다. 각 칸은 64×64 텍셀입니다. GLSL의 `sampler2D checker`도 유닛 0을 읽습니다.

C++의 `sampler`에 다음 설정을 넣으세요. U와 V 모두 0~1 밖의 좌표를 반복해서 사용합니다.

~~~cpp
const auto t = GL_TEXTURE_2D;
glTexParameteri(t, GL_TEXTURE_WRAP_S, GL_REPEAT);
glTexParameteri(t, GL_TEXTURE_WRAP_T, GL_REPEAT);
room::generateMipmap(t);
glTexParameteri(t, GL_TEXTURE_MIN_FILTER,
                GL_LINEAR_MIPMAP_LINEAR);
glTexParameteri(t, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
~~~

`room::generateMipmap`은 Windows에서 [glGenerateMipmap](https://docs.gl/gl4/glGenerateMipmap)을 불러 호출합니다. 128×128의 원본부터 64×64, 32×32를 거쳐 1×1까지 총 8개 레벨이 생깁니다.

축소할 때는 인접한 두 밉 레벨에서 각각 주변의 네 텍셀을 선형 보간한 뒤 두 결과를 다시 섞습니다. 이 방식이 삼선형 필터링입니다. 확대할 때는 기본 레벨에서 이웃한 텍셀을 선형 보간합니다. [필터 설정 참고](https://docs.gl/gl4/glTexParameter)

## 2. 바닥만 샘플링하기

GLSL `shade`에서 물체 번호가 1인 바닥에만 무늬를 씌웁니다. 한 장에 두 칸씩 들어 있으므로 가로로 48회 반복하면 96칸이 만들어집니다.

~~~glsl
if (objectID != 1) return base;
vec2 tiles = uv * vec2(48.0, 32.0);
return texture(checker, tiles).rgb;
~~~

## 3. 오류 재현과 복구

밉맵 생성 호출을 빼고 두 필터를 모두 `GL_NEAREST`로 바꾸세요. 축소할 때도 원본에서 가장 가까운 텍셀 하나를 선택합니다. 바닥의 먼 쪽에서 계단 모양과 불규칙한 줄을 찾으세요. 밉맵을 다시 생성하고 필터를 복원합니다. 밉맵이 없는 상태에서 밉맵을 요구하는 축소 필터를 쓰면 텍스처가 불완전해질 수 있습니다.

영상 크기 조절도 무늬에 영향을 줍니다. 두 PPM 파일을 100% 배율로 열고 화면 오른쪽 바닥에서 같은 영역을 비교하세요.

## 4. 도전 과제

반복 수를 `vec2(24.0, 16.0)`으로 줄이세요. 같은 거리에서 한 칸의 폭이 두 배가 됩니다. 화면 왼쪽 위가 원점일 때 y=486, x=610~739에서 밝고 어두운 경계가 약 16개에서 8개로 줄어드는지 비교하세요. GPU별 필터 정밀도에 따라 경계의 수치가 조금 다를 수 있습니다.

## 결과 검증

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Start.exe --capture frame.ppm
~~~

[자동 검사](CheckFrame.cmake)는 완성·오류·도전 예제가 각각 의도한 화면을 출력하는지 검사합니다. 편집한 Start의 결과는 960×540 해상도의 `frame.ppm`을 [기준 화면](Reference)과 비교해 확인하세요.

[방과 카메라](../../Shared/scene.h) · [GLSL 입력과 출력](../ShaderCommon/room.cpp) · [창과 캡처](../Common/lab.cpp)
