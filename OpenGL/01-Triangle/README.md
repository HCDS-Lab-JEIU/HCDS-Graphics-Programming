# OpenGL 01 · 삼각형을 그리는 세 개의 정점

[HCDS Lab에서 영상 보기](https://hcds-optix-lab.aister.chatgpt.site/programming.html) · [GitHub에서 영상과 자막 받기](https://github.com/HCDS-Lab-JEIU/HCDS-Graphics-Programming/releases/tag/gl01-v1.0)

**숫자 하나를 바꾸면 왜 삼각형이 사라질까요?** 세 정점의 위치와 색을 직접 지정하고, 빌드가 성공해도 도형이 보이지 않는 상황을 재현합니다.

| 시작 | 완성 | 도전 |
|---|---|---|
| ![남색 배경만 보이는 시작 화면](Reference/Start.png) | ![윗점이 가운데 있는 파란 삼각형](Reference/Solution.png) | ![윗점이 오른쪽으로 이동한 삼각형](Reference/Challenge.png) |
| [Start/main.cpp](Start/main.cpp) | [Solution/main.cpp](Solution/main.cpp) | [Challenge/main.cpp](Challenge/main.cpp) |

이론 복습 · [01 프리미티브와 3차원 공간 표현](https://hcds-optix-lab.aister.chatgpt.site/courses.html#01) · [03 래스터라이제이션](https://hcds-optix-lab.aister.chatgpt.site/courses.html#03)

## 1. 빈 창 실행하기

Windows에서 Visual Studio의 **C++를 사용한 데스크톱 개발** 워크로드, Windows SDK, CMake와 OpenGL 3.3 Core 이상을 지원하는 그래픽 드라이버를 준비합니다. 예제는 C++17과 Windows의 WGL을 사용합니다. 별도로 그래픽 라이브러리를 내려받을 필요는 없습니다.

`OpenGL/01-Triangle` 폴더에서 PowerShell을 열고 실행합니다. 아래 경로는 CMake의 Visual Studio 생성기를 기준으로 합니다.

~~~powershell
cmake -S . -B build
cmake --build build --config Release --target Start
.\build\Release\Start.exe
~~~

짙은 남색 배경이 보이면 준비가 끝났습니다. **Esc**로 창을 닫습니다. 이후에는 [Start/main.cpp](Start/main.cpp)만 수정합니다. 매번 저장하고 위의 **마지막 두 명령**으로 빌드하고 실행합니다.

## 2. 삼각형 그리기

`positions` 배열의 여섯 값을 아래와 같이 입력합니다. 한 줄이 한 정점의 가로 좌표 x와 세로 좌표 y입니다. 이 예제에서는 화면 중앙이 원점이고 x는 오른쪽, y는 위로 갈수록 커집니다.

~~~cpp
const float positions[] = {
    -0.65f, -0.50f,
     0.65f, -0.50f,
     0.00f,  0.65f
};
~~~

아래쪽 `glDrawArrays` 앞의 `//`를 지워 호출을 활성화합니다.

~~~cpp
glDrawArrays(GL_TRIANGLES, 0, 3);
~~~

배열의 0번 정점부터 3개를 읽어 삼각형 한 개를 그립니다. 저장하고 다시 빌드해 파란 삼각형을 확인합니다.

## 3. 색을 바꾸고 삼각형을 지워 보기

1. 가운데 GLSL 코드에서 `outColor`를 `vec4(1.0, 0.4, 0.08, 1.0)`로 바꿉니다. 빨강, 초록, 파랑, 알파 순서입니다. 실행하면 같은 자리에 주황색 삼각형이 나타납니다.
2. `glDrawArrays`의 마지막 인수를 `3`에서 `2`로 바꿉니다. 실행하면 남색 배경만 남습니다. `GL_TRIANGLES`는 정점 세 개씩 묶으므로 정점 두 개로는 완성되는 삼각형이 없습니다.
3. 마지막 인수를 `3`으로, 색을 `vec4(0.08, 0.65, 1.0, 1.0)`로 복구합니다. 다시 실행한 결과를 [완성 화면](Reference/Solution.png)과 비교합니다.

## 4. 도전 과제

밑변을 움직이지 않고 윗점만 오른쪽으로 옮겨 보세요. 여섯 값 중 무엇을 바꿨는지, 이동 전후의 넓이가 왜 같은지 적습니다.

<details>
<summary>풀이와 검산</summary>

세 번째 정점의 x, 즉 배열의 다섯 번째 값을 `0.35f`로 바꿉니다. 두 경우 모두 정규화된 좌표에서 밑변은 1.30, 높이는 1.15입니다. 넓이는 `1.30 × 1.15 ÷ 2 = 0.7475`입니다. 실제 화면의 경계에서 채워지는 픽셀 개수는 표본 위치에 따라 조금 달라질 수 있습니다.

[도전 코드 확인](Challenge/main.cpp)

</details>

## 결과 확인과 오류 찾기

창을 띄우는 대신 영상처럼 GPU가 그린 프레임을 저장하려면 아래 명령을 사용합니다. `frame.ppm`에 960 × 540 RGB 이미지가 저장됩니다. 같은 파일명으로 다시 실행하면 덮어씁니다.

~~~powershell
.\build\Release\Start.exe --capture frame.ppm
~~~

기준 예제 두 개를 빌드하고, GPU 출력의 배경색과 삼각형의 위치가 예상과 맞는지 자동 검사할 수 있습니다. 수정 중인 `Start`는 검사에서 제외합니다.

~~~powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

| 증상 | 확인할 내용 |
|---|---|
| 수정한 색이 그대로입니다. | 기존 실행 창을 닫았는지, `Start/main.cpp`를 저장한 뒤 `Start`를 다시 빌드했는지 확인합니다. |
| 남색 배경만 보입니다. | 세 점이 일직선인지, 호출이 주석 처리돼 있는지, 마지막 인수가 3인지 확인합니다. |
| `Fragment shader failed`가 표시됩니다. | C++ 문자열 내부의 GLSL 변수 이름과 세미콜론을 확인합니다. 컴파일 로그의 줄 번호는 `#version`부터 셉니다. |
| OpenGL 컨텍스트를 만들 수 없습니다. | 그래픽 제조사 드라이버 설치와 현재 세션의 OpenGL 3.3 Core 지원 여부를 확인합니다. |

[공통 코드](Common/lab.cpp)는 창 생성, 정점 버퍼 업로드, 셰이더 컴파일, 프레임 출력을 담당합니다. 다음 실습에서는 배열의 여섯 값이 GPU까지 전달되는 과정을 추적합니다.

API 참고 · [Microsoft Learn의 glDrawArrays 매개변수 설명](https://learn.microsoft.com/en-us/windows/win32/opengl/gldrawarrays)
