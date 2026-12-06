# 01 — Por onde começar?

Já teve curiosidade de entender como um programa funciona?

Vamos preparar nosso computador, conhecer algumas ferramentas e executar nosso
primeiro programa em Hurtip.

Não precisa entender tudo de primeira. Vamos aprender enquanto experimentamos.

## Afinal, o que é programar?

Programar é escrever instruções para que um computador realize tarefas.

Podemos criar jogos, organizar arquivos, automatizar atividades ou desenvolver
ferramentas para resolver problemas.

Uma linguagem de programação permite escrever essas instruções. A Hurtip é uma
dessas linguagens.

Observe:

```hurtip
view("Olá, mundo!")
```

Resultado esperado:

```text
Olá, mundo!
```

Uma única instrução já é suficiente para criar um pequeno programa.

## Como o computador entende nosso código?

A Hurtip utiliza um interpretador, responsável por analisar e executar as
instruções que escrevemos.

De forma simplificada:

```text
Código Hurtip
     |
     v
Interpretador
     |
     v
Resultado
```

Para começar, precisamos preparar esse interpretador em nosso computador.

## O que precisamos?

Neste guia, vamos utilizar Linux. Se você utiliza Windows ou macOS, alguns
passos poderão ser diferentes.

| Ferramenta      | Responsabilidade               |
| --------------- | ------------------------------ |
| Git             | Obter os arquivos da Hurtip.   |
| GCC/G++         | Compilar o interpretador.      |
| CMake           | Organizar a compilação.        |
| Editor de texto | Escrever e modificar código.   |
| Terminal        | Executar comandos e programas. |

Vamos conhecer essas ferramentas conforme precisarmos delas.

## Já utilizou um terminal?

O terminal permite interagir com o computador utilizando comandos.

Abra o terminal e experimente:

| Comando            | O que faz?                        |
| ------------------ | --------------------------------- |
| `pwd`              | Mostra o caminho da pasta atual.  |
| `ls`               | Lista arquivos e pastas.          |
| `cd nome-da-pasta` | Entra em uma pasta.               |
| `cd ..`            | Retorna ao diretório superior.    |
| `cd ~`             | Retorna ao seu diretório pessoal. |

Experimente executar esses comandos e observe o que acontece.

## Preparando o ambiente

Se estiver utilizando Debian, Ubuntu ou uma distribuição compatível com APT,
execute:

```bash
sudo apt update
sudo apt install git build-essential cmake
```

O primeiro comando atualiza as informações sobre os pacotes disponíveis. O
segundo instala as ferramentas necessárias.

O `sudo` permite executar comandos com privilégios administrativos.

Caso o terminal solicite sua senha, é normal que nenhum caractere apareça
durante a digitação.

### Verificando a instalação

Execute:

```bash
git --version
g++ --version
cmake --version
```

Esses comandos mostram as versões das ferramentas instaladas.

A Hurtip precisa de um compilador com suporte a C++17 e do CMake 3.16 ou
superior.

## Vamos buscar a Hurtip?

O código-fonte da Hurtip está disponível publicamente no GitHub.

Escolha uma pasta onde deseja armazenar o projeto e execute:

```bash
git clone https://github.com/Hurtip/Hurtip.git

cd Hurtip
```

O comando `git clone` baixa uma cópia do repositório e seu histórico de
alterações.

Agora execute:

```bash
ls
```

Você encontrará os arquivos e diretórios que fazem parte da linguagem.

Pode explorar. O código está aberto.

[Conheça o repositório da Hurtip](https://github.com/Hurtip/Hurtip).

## Compilando a Hurtip

O interpretador da Hurtip foi desenvolvido em C++.

Precisamos gerar um programa executável a partir do seu código-fonte. Esse
processo é chamado de compilação.

Dentro da pasta `Hurtip`, execute:

```bash
cmake -S . -B build

cmake --build build
```

| Comando               | Responsabilidade                    |
| --------------------- | ----------------------------------- |
| `cmake -S . -B build` | Configura o ambiente de compilação. |
| `cmake --build build` | Compila o projeto.                  |

Dependendo do computador, esse processo poderá levar algum tempo.

Se a compilação terminar sem erros, o interpretador estará disponível na pasta
`build`.

## Hora de experimentar

Utilizando um editor de texto, crie um arquivo chamado `hello.hurtip` dentro da
pasta `Hurtip`.

Escreva:

```hurtip
view("Olá, mundo!")
```

Salve o arquivo e execute no terminal:

```bash
./build/hurtip hello.hurtip
```

Resultado esperado:

```text
Olá, mundo!
```

Se essa mensagem apareceu, você acabou de executar seu primeiro programa escrito
em Hurtip.

## E se mudarmos alguma coisa?

Abra novamente o arquivo `hello.hurtip` e modifique seu conteúdo:

```hurtip
view("Primeiro experimento")
view("Explorando a Hurtip")
view("O que acontece agora?")
```

Salve e execute novamente:

```bash
./build/hurtip hello.hurtip
```

Antes de executar, tente imaginar o resultado.

Agora experimente:

- Modificar as mensagens.
- Alterar a ordem das instruções.
- Adicionar ou remover uma linha.

Compare suas expectativas com o resultado.

Observar, experimentar e investigar também fazem parte da lógica de programação.

[Explore como pensar sobre um problema](logic/01-problem-solving.md).

## Por que o arquivo termina com .hurtip?

Assim como `.txt` identifica arquivos de texto e `.png` identifica imagens, a
extensão `.hurtip` identifica arquivos de código da linguagem.

Você pode utilizar um editor de texto simples ou um editor desenvolvido para
programação.

A Hurtip também possui uma extensão para o Visual Studio Code que facilita a
identificação visual dos elementos da linguagem.

[Conheça a extensão para VS Code](../vscode-extension.md).

## Alguma coisa não funcionou?

Antes de tentar novamente, confira:

- As ferramentas foram instaladas?
- Você está dentro da pasta `Hurtip`?
- A compilação terminou sem erros?
- O arquivo foi salvo como `hello.hurtip`?
- O comando foi escrito corretamente?

Leia as mensagens apresentadas no terminal. Elas podem ajudar a identificar o
problema.

Se ainda tiver dificuldades, consulte a documentação, utilize a IA ou converse
com a comunidade.

## A IA também pode ajudar

Encontrou um comando que não compreende?

Experimente perguntar:

> Estou começando a aprender programação. Explique o que fazem os comandos git
> clone, cmake -S . -B build e cmake --build build.

Se encontrar um erro:

> Estou tentando compilar a Hurtip. Ajude-me a compreender esta mensagem de erro
> antes de sugerir uma solução.

Informe seu sistema operacional, compartilhe a mensagem de erro e forneça a
documentação da linguagem.

A IA pode cometer erros. Evite executar comandos que não compreende,
principalmente aqueles que utilizam `sudo`, removem arquivos ou modificam
configurações do sistema.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## O que aprendemos?

| Conceito           | O que descobrimos?                              |
| ------------------ | ----------------------------------------------- |
| Programação        | Escrever instruções para realizar tarefas.      |
| Interpretador      | Analisar e executar código.                     |
| Terminal           | Interagir com o computador utilizando comandos. |
| Git                | Obter e acompanhar projetos.                    |
| Compilação         | Gerar um executável a partir do código-fonte.   |
| Arquivos `.hurtip` | Armazenar instruções da linguagem.              |

Não precisa memorizar esses conceitos. Eles começarão a fazer mais sentido
conforme você desenvolver seus projetos.

## Quer explorar mais?

- [Lógica de programação](logic/README.md).
- [Primeiros passos](../getting-started.md).
- [Referência da linguagem](../language-reference.md).
- [Arquitetura da Hurtip](../architecture.md).
- [Extensão para VS Code](../vscode-extension.md).

Agora que temos a Hurtip funcionando, podemos começar a construir algumas
coisas.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:**
[Antes de começar, conheça algumas coisas](00-before-starting.md).

**Próxima etapa:** [Vamos criar algo?](02-first-program.md).

[Voltar ao guia de aprendizado](README.md).
