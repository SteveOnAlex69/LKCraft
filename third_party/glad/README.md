# Generated GLAD 2 loader

Generator: [GLAD 2.0.8](https://pypi.org/project/glad2/2.0.8/), upstream [Dav1dde/glad](https://github.com/Dav1dde/glad/tree/v2.0.8).

- API: OpenGL 3.3
- Profile: Core
- Language: C/C++
- Extensions: none
- Separate files: `src/gl.c`, `include/glad/gl.h`, `include/KHR/khrplatform.h`
- Reproducible mode: uses GLAD 2.0.8's bundled Khronos specifications
- Built-in platform loader: disabled; initialize later with `gladLoadGL` and GLFW's procedure callback

These generated files are project sources. Normal CMake builds compile them directly without Python, GLAD downloads, or regeneration.

To regenerate from the project root in PowerShell:

```powershell
python -m venv .tools/glad2-env
.\.tools\glad2-env\Scripts\python.exe -m pip install --index-url https://pypi.org/simple glad2==2.0.8 Jinja2==3.1.6 MarkupSafe==3.0.4
.\.tools\glad2-env\Scripts\python.exe -m glad --api gl:core=3.3 --extensions= --out-path third_party/glad --reproducible c
```

The explicit empty `--extensions=` selects zero extensions in PowerShell. Omitting that option would select all extensions. Do not add `--header-only`; the C source must remain a separate translation unit.

`LICENSE` is copied from the official GLAD 2.0.8 package. Generated-file SPDX declarations and Khronos notices are preserved in the source and headers. See [upstream licensing](https://github.com/Dav1dde/glad#license) for the generator and generated-code license choices.
