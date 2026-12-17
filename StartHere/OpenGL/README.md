# HCDS Lab · OpenGL 3.3과 GLSL로 처음 그리는 삼각형

[GL00 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL00) · [OpenGL 실습과 해설](../Practice.md#gl00) · [GS00 재생](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GS00) · [전체 수강 순서](../README.md)

목표는 빈 폴더에서 프로그램을 만들고, 창에 색이 보이기까지 각 파일이 하는 일을 설명하는 것입니다. 같은 폴더의 완성 예제로 먼저 실행해도 좋습니다.

## 1. 도구 확인

1. Windows에서 Visual Studio Installer를 열고 **수정 → C++를 사용한 데스크톱 개발**을 선택합니다. x64/x86용 MSVC, Windows SDK와 Windows용 C++ CMake 도구를 확인하고 설치합니다.
2. 그래픽 카드 제조사의 드라이버를 설치합니다. 이 예제는 OpenGL 3.3 Core 이상을 지원하는 드라이버가 필요합니다. GLSL 컴파일러는 이 드라이버를 통해 사용합니다.
3. Visual Studio의 **Developer PowerShell**에서 `cmake --version`을 확인합니다. 예제 자체의 최솟값은 3.20입니다. [VS 2022 생성기](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2017%202022.html)는 3.21 이상, [VS 2026 생성기](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html)는 4.2 이상이 필요합니다.
4. GLAD의 로더 생성에 Python 3과 Jinja2를 사용합니다. Python이 없는 PC는 [Windows용 Python](https://www.python.org/downloads/windows/)을 설치하고 실행 파일의 위치를 확인합니다. 아래 첫 줄에서 본인이 설치한 Python 3의 `python.exe` 파일을 선택합니다. 파일 경로는 따옴표 없이 입력하세요.

```powershell
$PythonExe = Read-Host '설치한 Python 3의 python.exe 전체 경로'
& $PythonExe -c "import jinja2; print(jinja2.__version__)"
```

Jinja2 모듈이 없다는 오류가 나오면 같은 터미널에서 `& $PythonExe -m pip install Jinja2`로 설치하고 다시 확인합니다. Python은 빌드 때만 사용합니다.

## 2. 파일 네 개 만들기

빈 폴더에 아래 파일을 하나씩 만들고 연결된 원본의 내용을 입력합니다. 인코딩은 UTF-8로 저장하고 확장자 뒤에 `.txt`가 붙지 않게 합니다. 내려받은 예제로 시작할 때는 `StartHere/OpenGL` 폴더를 사용합니다.

| 파일 | 확인할 부분 |
| --- | --- |
| [CMakeLists.txt](CMakeLists.txt) | GLFW 3.4와 GLAD 2.0.8을 처음 구성할 때 내려받아 해시를 검사합니다. `target_link_libraries`에서 두 라이브러리를 연결합니다. |
| [triangle.vert](triangle.vert) | 정점별 위치와 색을 받습니다. `gl_Position`의 마지막 값이 1이므로 원근 나눗셈 후에도 입력한 x, y가 유지됩니다. |
| [triangle.frag](triangle.frag) | 삼각형 내부에서 보간된 색을 받아 알파 1로 출력합니다. |
| [main.cpp](main.cpp) | 창, OpenGL 컨텍스트, 로더, 셰이더 프로그램과 버퍼를 준비하고 렌더 루프를 실행합니다. |

## 3. 구성과 실행

네 파일이 있는 폴더에서 위와 **같은 PowerShell**을 사용합니다. 첫 구성에는 GitHub에 접속할 수 있는 인터넷 연결이 필요합니다.

```powershell
cmake -S . -B build -A x64 "-DPython_EXECUTABLE=$PythonExe"
cmake --build build --config Release --target Triangle
.\build\Release\Triangle.exe
```

첫 명령에서 `Building for: Visual Studio`와 Python 경로를 확인합니다. 다른 빌드 도구가 기본값이면 새 빌드 폴더를 지정하고 첫 명령에 `-G "Visual Studio 18 2026"` 또는 `-G "Visual Studio 17 2022"`를 추가합니다. 실행할 때 콘솔에 GPU 이름, OpenGL과 GLSL 버전이 나옵니다. 960×540 창에 어두운 남색 배경과 위쪽 산호색, 왼쪽 아래 청록색, 오른쪽 아래 파란색이 부드럽게 섞인 삼각형이 보여야 합니다.

**빌드가 멈췄을 때**　구성은 성공했는데 병렬 빌드가 진행되지 않으면 해당 빌드를 중단하고 같은 터미널에서 한 작업으로 다시 빌드해 봅니다. 이 방법으로 성공했다면 이후 명령에서도 `build` 대신 `build-single`을 사용합니다.

```powershell
cmake -S . -B build-single -A x64 "-DPython_EXECUTABLE=$PythonExe"
cmake --build build-single --config Release --target Triangle --parallel 1
.\build-single\Release\Triangle.exe
```

## 4. 첫 프레임 따라가기

`cmake --open build`로 솔루션을 열고 **Debug / x64**에서 `Triangle`을 시작 프로젝트로 선택합니다. `main.cpp`의 다음 세 곳을 클릭해 F9로 중단점을 걸고 F5로 실행합니다.

1. `gladLoadGL` 직전까지 [GLFW](https://www.glfw.org/docs/latest/quick_guide.html)가 창을 만들고 현재 스레드에 컨텍스트를 연결합니다. [GLAD](https://github.com/Dav1dde/glad/wiki/C)가 이 컨텍스트에서 OpenGL 함수 주소를 얻습니다.
2. `glVertexAttribPointer`에서 VBO에 저장한 한 정점의 크기는 실수 5개, 즉 20바이트입니다. VAO의 속성 0은 처음 두 값, 속성 1은 8바이트 뒤부터 색 세 값을 읽습니다. 두 번호가 `triangle.vert`의 `location`과 일치하는지 확인합니다.
3. `glDrawArrays`에서 삼각형 하나에 정점 세 개를 사용합니다. F10으로 `glfwSwapBuffers`까지 실행하면 화면이 갱신됩니다. F9로 해당 중단점을 해제하고 F5로 계속 실행합니다.

## 5. GLSL 컴파일 오류 고치기

[GS00 · GLSL 파일과 컴파일](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GS00) · [실습과 해설](../Practice.md#gs00)

창을 닫고 `triangle.frag`에서 `fragmentColor = vec4(vertexColor, 1.0);` 끝의 세미콜론을 지웁니다. 파일을 저장한 뒤 같은 PowerShell에서 `.\build\Release\Triangle.exe`를 다시 실행합니다. `triangle.frag compile error`와 그래픽 드라이버가 알려 주는 위치를 읽습니다. 오류가 닫는 중괄호에 표시되면 바로 앞 문장도 확인합니다.

세미콜론을 되돌리고 `vec4(1.0, 0.85, 0.15, 1.0)`로 우변을 바꿔 보세요. 다시 실행했을 때 삼각형 전체가 노란색이면 조각 셰이더 수정에 성공한 것입니다. 원래 색으로 복원하려면 우변을 `vec4(vertexColor, 1.0)`으로 돌립니다.

이 예제는 `SHADER_DIR`에 원본 폴더 경로를 기록합니다. GLSL은 시작할 때마다 원본에서 읽어 컴파일하므로 저장 후 프로그램만 재실행합니다. C++ 코드는 수정 후 다시 빌드해야 합니다. 프로젝트 폴더를 옮긴 뒤에는 새 빌드 폴더를 사용해 다시 구성합니다.

**다음 수업**　GL00 뒤에는 [OpenGL 01 · 첫 삼각형](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL01)을, 04강을 마치고 GS00을 들었다면 [GLSL 05 · UV와 법선](https://hcds-optix-lab.aister.chatgpt.site/programming.html#GL05)을 여세요.
