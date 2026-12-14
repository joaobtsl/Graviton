# Graviton — Guia de CMake e Ninja

Guia rápido de configuração, compilação e manutenção do projeto **Graviton** (C++20) pelo terminal.

## 1. Quem faz o quê?

| Ferramenta | Responsabilidade |
|---|---|
| **CMake** | Lê o `CMakeLists.txt`, configura o projeto e gera arquivos para um sistema de build. |
| **Ninja** | Executa as tarefas de build e recompila apenas o necessário. |
| **GCC (`g++`) / MSVC (`cl`)** | Compilam o código C++ e, com as ferramentas de linkedição, produzem o executável. |

Os arquivos têm funções diferentes:

- `CMakeLists.txt`: define **o que construir**, os arquivos-fonte, o padrão C++ e as flags de compilação.
- `CMakePresets.json`: define **como configurar e compilar** em diferentes ambientes (perfis compartilháveis).
- `CMakeUserPresets.json`: opcional, para ajustes **pessoais**; normalmente não deve ser versionado.
- `cmake-build-*/` e `build/`: pastas **geradas**, que não devem ser versionadas.

> Execute os comandos abaixo na **raiz do repositório**, onde estão `CMakeLists.txt` e `CMakePresets.json`.

## 2. Perfis do Graviton

| Preset | Compilador | Tipo | Diretório de build |
|---|---|---|---|
| `gcc-debug` | GCC | Debug | `cmake-build-debug-gcc/` |
| `gcc-release` | GCC | Release | `cmake-build-release-gcc/` |
| `msvc-debug` | MSVC | Debug | `cmake-build-debug-msvc/` |
| `msvc-release` | MSVC | Release | `cmake-build-release-msvc/` |

Todos utilizam **Ninja**. Os perfis `Debug` favorecem a depuração; os perfis `Release` aplicam as otimizações padrão do CMake para cada compilador.

## 3. Os comandos essenciais

### Conferir a instalação

```powershell
cmake --version
```

Mostra a versão instalada do CMake.

### Listar configurações disponíveis

```powershell
cmake --list-presets
```

Lista os *configure presets* definidos em `CMakePresets.json`.

### Configurar o projeto

```powershell
cmake --preset gcc-debug
```

Seleciona o compilador, o gerador Ninja, o tipo de build e o diretório de saída. **Configurar não é compilar.**

### Compilar o projeto

```powershell
cmake --build --preset gcc-debug
```

Executa o build, usando as definições do *build preset* correspondente. Após configurar pela primeira vez, normalmente basta repetir esse comando quando o código mudar.

### Executar os testes

```powershell
ctest --test-dir cmake-build-debug-gcc --output-on-failure
```

O CTest executa `graviton_tests`, que reúne nove grupos de testes. O projeto também gera a biblioteca estática reutilizável `graviton_core` e o executável de console `graviton`. Os testes são habilitados por padrão; se `BUILD_TESTING` estiver desativado no cache, reconfigure com `cmake --preset gcc-debug -DBUILD_TESTING=ON`.

Para os demais perfis, use o diretório correspondente da tabela: `cmake-build-release-gcc`, `cmake-build-debug-msvc` ou `cmake-build-release-msvc`.

### Listar presets de compilação

```powershell
cmake --build --list-presets
```

Mostra os *build presets* disponíveis.

## 4. Usando outros perfis

Basta substituir o nome do preset:

```powershell
# GCC / Release
cmake --preset gcc-release
cmake --build --preset gcc-release

# MSVC / Debug
cmake --preset msvc-debug
cmake --build --preset msvc-debug

# MSVC / Release
cmake --preset msvc-release
cmake --build --preset msvc-release
```

**Atenção ao MSVC:** `cl.exe`, o linker e as bibliotecas do Visual Studio devem estar disponíveis em um ambiente preparado (por exemplo, o **x64 Native Tools Command Prompt for VS**). Um terminal PowerShell comum pode não ter esse ambiente configurado. No CLion, a toolchain do Visual Studio pode cuidar disso.

## 5. Limpeza e solução de problemas

### Limpar os produtos do build e recompilar

```powershell
cmake --build --preset gcc-debug --clean-first
```

Solicita uma limpeza dos produtos de compilação antes de construir novamente. **Não é o mesmo que apagar o diretório inteiro ou redefinir o cache do CMake.**

### Reconfigurar com cache novo

```powershell
cmake --fresh --preset gcc-debug
```

Recria o cache e os arquivos internos de configuração do CMake no diretório de build, sem apagar o código-fonte. Requer **CMake 3.24 ou superior**. É útil quando uma configuração anterior ficou inconsistente; pode não resolver uma troca de gerador/compilador num diretório já usado — nesse caso, prefira um diretório de build novo ou remova o antigo com cuidado.

### Listar os alvos disponíveis no build Ninja

Após configurar o preset `gcc-debug`:

```powershell
cmake --build cmake-build-debug-gcc --target help
```

Mostra os alvos de build disponíveis, incluindo `graviton_core`, `graviton`, `graviton_tests` (com `BUILD_TESTING` ativado) e alvos auxiliares gerados pelo Ninja.

### Compilar apenas um alvo específico

```powershell
cmake --build --preset gcc-debug --target graviton
```

Útil para compilar apenas o executável e suas dependências; para compilar os testes, use o alvo `graviton_tests`.

## 6. Flags de compilação: onde ficam?

O `CMakeLists.txt` do Graviton já define C++20 e avisos por compilador:

| GCC | MSVC |
|---|---|
| `-Wall` | `/W4` |
| `-Wextra` | `/permissive-` |
| `-Wpedantic` | `/Zc:__cplusplus` |
| `-Wconversion` | `/utf-8` |
| `-Wshadow` | — |

Essas opções estão no **`CMakeLists.txt`**, não precisam ser repetidas no JSON. Debug e Release também recebem flags padrão da configuração escolhida. Neste estágio, não é necessário ativar manualmente `-ffast-math`, `-march=native`, LTO ou tratar todos os avisos como erros.

## 7. O que versionar no GitHub?

**Versionar:** `CMakeLists.txt`, `CMakePresets.json`, código em `src/`, cabeçalhos em `include/`, testes em `tests/` e documentação.

**Não versionar:** diretórios `cmake-build-*/` e `build/`, caches, objetos, executáveis e `CMakeUserPresets.json`.

O `.gitignore` atual já ignora as pastas `cmake-build-*/` e `build/`. Vale acrescentar `CMakeUserPresets.json` para evitar que ajustes locais sejam enviados acidentalmente.

## 8. Configuração manual sem presets (para entender o mecanismo)

É possível usar CMake sem `CMakePresets.json`:

```powershell
cmake -S . -B cmake-build-debug-gcc -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
cmake --build cmake-build-debug-gcc --parallel 22
```

- `-S .`: pasta dos fontes.
- `-B ...`: pasta dos arquivos gerados.
- `-G Ninja`: gerador.
- `-D...`: variável de configuração no cache do CMake.
- `--parallel 22`: limite de tarefas paralelas. É opcional; os presets de build compartilhados também definem 22 tarefas.

Os presets apenas armazenam essas opções em um formato padronizado e reutilizável.

## 9. Fluxo de trabalho recomendado

**Primeira vez em uma máquina ou ao criar um diretório de build:**

```powershell
cmake --list-presets
cmake --preset gcc-debug
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure
```

**Depois de editar código C++:**

```powershell
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure
```

**Para testar Release:**

```powershell
cmake --preset gcc-release
cmake --build --preset gcc-release
ctest --test-dir cmake-build-release-gcc --output-on-failure
```

> **Regra prática:** `cmake --preset ...` **configura**; `cmake --build --preset ...` **compila**. O Ninja executa a compilação, e GCC/MSVC processam o código C++.
