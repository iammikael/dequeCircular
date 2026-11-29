# Deque Circular com animações (C + SDL3)

Trabalho 2 de **Laboratório de Programação II** (Sistemas de Informação, UFGD).

Programa em C que implementa um **deque circular duplamente encadeado** e mostra, com animações feitas em **SDL3**, as operações de inserção e remoção nas duas pontas, incluindo os ponteiros `prox` e `prev` e a ligação circular entre o último e o primeiro nó.

**Autores:** Mikael e Pessoa 2

---

## Como funciona

Cada nó guarda um valor e dois ponteiros (`prev` e `prox`). O último nó aponta de volta para o primeiro, e o deque guarda só o ponteiro `inicio`; o fim é sempre `inicio->prev`.

| Operação | Função | Custo |
|---|---|---|
| Inserir no início | `deque_inserir_inicio` | O(1) |
| Inserir no fim | `deque_inserir_fim` | O(1) |
| Remover do início | `deque_remover_inicio` | O(1) |
| Remover do fim | `deque_remover_fim` | O(1) |

### Controles

| Tecla | Ação |
|---|---|
| `I` | Inserir um valor aleatório (10 a 99) no início |
| `F` | Inserir um valor aleatório (10 a 99) no fim |
| `D` | Remover do início |
| `R` | Remover do fim |
| `ESC` | Sair |

### Cores na animação

- **Azul:** nós que já estão no deque
- **Verde:** nó sendo inserido
- **Vermelho:** nó sendo removido
- **Seta amarela:** ligação circular (último → primeiro)

---

## Estrutura do projeto

```
.
├── main.c           # Janela SDL3, laço principal, teclado, desenho e animações
├── deque.c          # Operações do deque (sem SDL)
├── deque.h          # Structs No e Deque e protótipos das funções
├── teste_deque.c    # Teste da lógica no terminal (sem SDL)
├── SDL3.dll         # Biblioteca dinâmica do SDL3 (precisa ficar ao lado do .exe)
└── README.md
```

---

## Requisitos

- **Windows** (testado no Windows 10)
- **GCC** via MinGW-w64 (distribuição WinLibs)
- **SDL3** (versão usada: 3.2.20)
- Opcional: **Visual Studio Code** com a extensão *C/C++*

---

## Instalação das dependências

### 1. Compilador (MinGW-w64 / GCC)

1. Acesse <https://winlibs.com/> e baixe a versão **Win64** (o link do GitHub fica no meio da página).
2. Descompacte em um local de fácil acesso, por exemplo `C:\mingw64`.
3. Confirme que existe a pasta `C:\mingw64\bin` com o `gcc.exe`.
4. Deixe o `gcc` disponível no terminal:

   **Só para a janela atual do PowerShell:**
   ```powershell
   $env:Path += ";C:\mingw64\bin"
   gcc --version
   ```

   **Definitivo:** pesquise "Editar as variáveis de ambiente do sistema" no menu Iniciar → *Variáveis de Ambiente* → selecione `Path` em *Variáveis de usuário* → *Editar* → *Novo* → cole `C:\mingw64\bin` → OK. Feche e abra o terminal de novo.

### 2. SDL3

1. Acesse <https://github.com/libsdl-org/SDL/releases>.
2. Clique em **Show all assets** (os pacotes de desenvolvimento ficam escondidos).
3. Baixe o pacote de desenvolvimento para Windows, por exemplo `SDL3-devel-3.2.20-VC.zip`.
   - Se aparecer erro de link com o MinGW, use o pacote `SDL3-devel-...-mingw.zip` e a pasta `x86_64-w64-mingw32` dele.
4. Descompacte, por exemplo em `C:\SDL3-3.2.20`, e confira estas pastas:
   - `C:\SDL3-3.2.20\include` (arquivos `.h`)
   - `C:\SDL3-3.2.20\lib\x64` (contém `SDL3.lib` e `SDL3.dll`)

---

## Como compilar

Dentro da pasta do projeto (onde estão `main.c`, `deque.c` e `deque.h`):

```powershell
gcc main.c deque.c -o main.exe -I"C:/SDL3-3.2.20/include" -L"C:/SDL3-3.2.20/lib/x64" -lSDL3
```

Troque `C:/SDL3-3.2.20` pelo caminho onde você descompactou o SDL3.

- `-I` indica a pasta dos arquivos `.h`
- `-L` indica a pasta da biblioteca
- `-lSDL3` liga o programa ao SDL3

## Como executar

1. Copie a `SDL3.dll` para a pasta do projeto, ao lado do `main.exe`:
   ```powershell
   copy C:\SDL3-3.2.20\lib\x64\SDL3.dll .
   ```
2. Execute:
   ```powershell
   .\main.exe
   ```

Uma janela abre com o deque vazio. Use as teclas `I`, `F`, `D` e `R` para inserir e remover.

---

## Compilando pelo VSCode

1. Abra a pasta do projeto no VSCode.
2. Abra o `main.c`, clique na seta ao lado do botão de play e escolha **Run C/C++ File** → **C/C++: gcc.exe build and debug active file**. Isso cria o `.vscode/tasks.json` (pode dar erro nessa primeira vez).
3. Em `.vscode/tasks.json`, deixe o `args` assim, ajustando os caminhos:

   ```json
   "args": [
       "-fdiagnostics-color=always",
       "-g",
       "${fileDirname}\\main.c",
       "${fileDirname}\\deque.c",
       "-o", "${fileDirname}\\main.exe",
       "-I", "C:\\SDL3-3.2.20\\include",
       "-L", "C:\\SDL3-3.2.20\\lib\\x64",
       "-lSDL3"
   ],
   ```
4. Em `.vscode/c_cpp_properties.json`, adicione o caminho `C:/SDL3-3.2.20/include/` em `includePath` e confira o `compilerPath` (`...\\mingw64\\bin\\gcc.exe`).
5. Copie a `SDL3.dll` para a pasta do projeto e rode de novo.

---

## Testando só a lógica do deque (sem SDL)

O arquivo `teste_deque.c` testa as operações no terminal e não precisa de SDL:

```powershell
gcc teste_deque.c deque.c -o teste.exe
.\teste.exe
```

> `teste_deque.c` e `main.c` têm, cada um, uma função `main`. Compile-os **separadamente**, nunca juntos.

---

## Problemas comuns

| Mensagem | Causa e solução |
|---|---|
| `'gcc' não é reconhecido...` | O `gcc` não está no PATH. Veja o passo 1 da instalação. |
| `SDL3/SDL.h: No such file or directory` | O caminho do `-I` está errado. A pasta deve conter a subpasta `SDL3` com o `SDL.h`. |
| `cannot find -lSDL3` | O caminho do `-L` está errado, ou o pacote não é compatível com o MinGW. Use o pacote `-mingw.zip`. |
| `undefined reference to 'deque_...'` | Faltou compilar o `deque.c` junto com o `main.c`. |
| "A execução de código não pode continuar porque SDL3.dll não foi encontrado" | Copie a `SDL3.dll` para a mesma pasta do `main.exe`. |
| `multiple definition of 'main'` | `teste_deque.c` foi compilado junto com `main.c`. |

---

## Relatório

O relatório em PDF (estrutura, divisão de tarefas, dificuldades e execuções) acompanha este trabalho.
