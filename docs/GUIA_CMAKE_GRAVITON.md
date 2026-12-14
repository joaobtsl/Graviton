# Graviton — Guia de CMake e Ninja

Execute os comandos na raiz do repositório. O CMake configura o projeto e gera as regras de compilação. O Ninja executa essas regras com o compilador escolhido. O CTest executa os testes já compilados.

## Ambiente de desenvolvimento

Use CMake 3.21 ou superior para os perfis compartilhados, Ninja e um compilador com suporte a C++20. O [CMakeLists.txt](../CMakeLists.txt) aceita CMake 3.20 para configuração manual. A versão 3.21 é exigida pelo [CMakePresets.json](../CMakePresets.json).

- **GCC com MinGW-w64** requer `g++` e `ninja` no `PATH`.
- **MSVC** requer as ferramentas de C++ do Visual Studio ou Build Tools, o Windows SDK e o Ninja. Use o terminal de desenvolvimento x64 do Visual Studio. O perfil depende do ambiente externo para localizar `cl.exe`, o vinculador, os cabeçalhos e as bibliotecas.

Confira a instalação e liste os perfis de configuração e compilação.

```powershell
cmake --version
ninja --version
cmake --list-presets
cmake --build --list-presets
```

## Perfis e diretórios

Cada perfil usa o gerador Ninja e tem um diretório próprio. Debug facilita a depuração. Release usa as otimizações padrão do compilador definidas pelo CMake.

| Perfil | Compilador | Configuração | Diretório usado pelo CTest |
|---|---|---|---|
| `gcc-debug` | GCC | Debug | `cmake-build-debug-gcc` |
| `gcc-release` | GCC | Release | `cmake-build-release-gcc` |
| `msvc-debug` | MSVC | Debug | `cmake-build-debug-msvc` |
| `msvc-release` | MSVC | Release | `cmake-build-release-msvc` |

Os perfis de configuração e compilação têm os mesmos nomes. Eles não fixam o paralelismo de compilação. Para definir um limite local, use, por exemplo, `cmake --build --preset gcc-debug --parallel 4` ou defina `CMAKE_BUILD_PARALLEL_LEVEL` no ambiente. Como o projeto não define perfis de teste, passe o diretório da última coluna a `ctest --test-dir`. O [README](../README.md#build-and-run-on-windows) reúne os comandos completos para os quatro perfis.

## Configurar, compilar e testar

O exemplo usa GCC em Debug. Na primeira execução, configure o diretório, compile os alvos, execute os testes e rode a demonstração de três corpos.

```powershell
cmake --preset gcc-debug
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure
.\cmake-build-debug-gcc\graviton.exe
```

Depois de editar o código C++, repita a compilação e os testes. O Ninja recompila os arquivos afetados. O CTest usa o executável que estiver no diretório indicado.

### Alvos

| Alvo | Função |
|---|---|
| `graviton_core` | Biblioteca estática que implementa a simulação. |
| `graviton` | Executável de console que usa a biblioteca. |
| `graviton_tests` | Executável de testes que usa a mesma biblioteca, disponível com `BUILD_TESTING=ON`. |

Para listar os alvos ou compilar apenas um executável e suas dependências, use `--target`.

```powershell
cmake --build cmake-build-debug-gcc --target help
cmake --build --preset gcc-debug --target graviton
cmake --build --preset gcc-debug --target graviton_tests
```

### Interpretar os resultados

O CMake registra apenas `graviton_tests` no CTest. O indicador `1/1` conta os testes registrados. Confira se o resultado é `Passed`. Use `ctest --test-dir cmake-build-debug-gcc -V` para ver o resultado de cada um dos [nove grupos](ROADMAP.md#automated-test-groups). Se algum grupo falhar, o executável retorna um código diferente de zero.

Se o CTest não encontrar testes, confira o diretório e o valor de `BUILD_TESTING` no cache. A opção vem ativada por padrão. Para reativá-la em um diretório existente, configure e compile novamente.

```powershell
cmake --preset gcc-debug -DBUILD_TESTING=ON
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure
```

## Limpeza e solução de problemas

- Para recompilar os produtos do projeto mantendo o cache, use `cmake --build --preset gcc-debug --clean-first`.
- Para recriar o cache e os arquivos internos de configuração, use `cmake --fresh --preset gcc-debug` com CMake 3.24 ou superior. Em seguida, compile novamente.
- Se o MSVC usar o vinculador errado, abra um terminal de desenvolvimento x64 e confira `where.exe cl` e `where.exe link`. Reconfigure o perfil MSVC nesse ambiente. Mantenha os diretórios de GCC e MSVC separados.

## Opções de compilação e arquivos locais

O `CMakeLists.txt` exige C++20, desativa extensões do compilador e aplica as opções abaixo à biblioteca e aos executáveis.

| Compilador | Opções adicionais |
|---|---|
| GCC | `-Wall -Wextra -Wpedantic -Wconversion -Wshadow` |
| MSVC | `/W4 /permissive- /Zc:__cplusplus /utf-8` |

Mantenha os avisos sem tratá-los como erros na configuração de referência. Reserve fast-math, ajustes para a CPU local e LTO para experimentos que meçam o impacto na precisão e na portabilidade.

Versione os arquivos de configuração compartilhados. O [.gitignore](../.gitignore) cobre `CMakeUserPresets.json`, diretórios de compilação e extensões de bibliotecas estáticas e compartilhadas.

## Configuração manual

Para entender as opções de um perfil, configure o GCC em Debug em um diretório separado.

```powershell
cmake -S . -B build/manual-gcc -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
cmake --build build/manual-gcc --parallel 4
ctest --test-dir build/manual-gcc --output-on-failure
```

`-S` indica a pasta dos fontes, `-B` define a pasta de saída, `-G` escolhe o gerador e `-D` define variáveis no cache. O limite de quatro tarefas é apenas um exemplo local.
