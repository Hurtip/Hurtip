# 01 — Por onde começar?

Já teve curiosidade de entender como um programa funciona?

Antes de sair escrevendo código, vamos conhecer algumas ferramentas, preparar o
computador e executar nosso primeiro experimento com a Hurtip.

Se encontrar alguma palavra que ainda não conhece, continue explorando. Não
precisa entender tudo de primeira.

## Afinal, o que é programar?

Programar é escrever instruções para que um computador realize tarefas.

Pode ser algo simples, como exibir uma mensagem, ou algo mais elaborado, como
criar um jogo, organizar arquivos ou desenvolver uma ferramenta para resolver
algum problema.

Uma linguagem de programação permite escrever essas instruções.

A Hurtip é uma dessas linguagens.

## Algumas linhas já são um programa

Dá uma olhada nesse código:

```hurtip
view("Olá, mundo!")
```

O que você acha que acontece quando executamos essa instrução?

O resultado é:

```text
Olá, mundo!
```

Sim, isso já é um pequeno programa.

Uma única instrução foi suficiente para fazer o computador exibir uma mensagem.

Por enquanto, não precisa memorizar nada. Logo vamos experimentar outras
possibilidades.

## Como o computador entende isso?

O código que escrevemos em Hurtip precisa ser lido e executado por outro
programa.

Chamamos esse programa de interpretador.

Ele lê nossas instruções, analisa o código e executa as operações
correspondentes.

De forma simplificada, acontece algo assim:

```text
Código Hurtip
     |
     v
Interpretador
     |
     v
Resultado
```

Para começar a experimentar, precisamos ter esse interpretador funcionando no
computador.

## O que precisamos?

Neste guia, vamos utilizar Linux.

Se você utiliza Windows ou macOS, alguns passos de preparação podem ser
diferentes.

Estas são as ferramentas que vamos utilizar:

| Ferramenta      | Para que serve?                    |
| --------------- | ---------------------------------- |
| Git             | Obter os arquivos da Hurtip.       |
| GCC/G++         | Compilar o interpretador.          |
| CMake           | Preparar e organizar a compilação. |
| Editor de texto | Escrever e modificar código.       |
| Terminal        | Executar comandos e programas.     |

Talvez alguns desses nomes sejam novos para você.

Vamos conhecer cada ferramenta conforme precisarmos dela.

## Já utilizou um terminal?

O terminal permite interagir com o computador escrevendo comandos.

Em vez de abrir uma pasta clicando sobre ela, por exemplo, podemos navegar
utilizando algumas palavras.

Abra o terminal e experimente:

```bash
pwd
```

Esse comando mostra o caminho da pasta em que você está.

Agora tente:

```bash
ls
```

Você verá os arquivos e pastas presentes nesse local.

Outro comando interessante é:

```bash
cd ..
```

Ele permite voltar para a pasta anterior na hierarquia de diretórios.

Execute `pwd` novamente e veja o que mudou.

Esses são apenas alguns comandos. Existem muitos outros que você poderá
descobrir conforme utilizar o terminal.

## Preparando o ambiente

Se estiver utilizando Debian, Ubuntu ou uma distribuição Linux compatível,
execute:

```bash
sudo apt update
sudo apt install git build-essential cmake
```

Mas o que estamos fazendo aqui?

O primeiro comando atualiza as informações sobre os pacotes disponíveis no
sistema.

O segundo instala as ferramentas que precisamos para obter e compilar a Hurtip.

O `sudo` permite executar comandos com privilégios administrativos.

O terminal poderá solicitar sua senha. Durante a digitação, é normal que nenhum
caractere apareça na tela.

### Será que tudo foi instalado?

Vamos conferir:

```bash
git --version
g++ --version
cmake --version
```

Esses comandos mostram as versões das ferramentas instaladas.

A Hurtip precisa de um compilador com suporte a C++17 e do CMake 3.16 ou
superior.

Se algum comando não funcionar, confira a mensagem apresentada. Ela pode ajudar
a identificar o que está faltando.

## Vamos buscar a Hurtip

O código-fonte da Hurtip está disponível publicamente no GitHub.

O GitHub é um espaço onde pessoas compartilham código, desenvolvem projetos e
colaboram entre si.

Você pode explorar o projeto aqui:

https://github.com/Hurtip/Hurtip

Para obter uma cópia no seu computador, execute:

```bash
git clone https://github.com/Hurtip/Hurtip.git
```

O Git vai baixar os arquivos do projeto e seu histórico de alterações.

Agora entre na pasta criada:

```bash
cd Hurtip
```

Lembra do comando `ls`?

Experimente utilizá-lo novamente:

```bash
ls
```

Você encontrará diferentes arquivos e pastas que fazem parte da Hurtip.

Pode explorar o que quiser. O código está aberto.

Não precisa entender como tudo funciona neste momento.

## Compilando a Hurtip

O interpretador da Hurtip foi escrito em C++.

Para executá-lo, precisamos gerar um programa executável a partir do seu
código-fonte.

Esse processo é chamado de compilação.

Dentro da pasta `Hurtip`, execute:

```bash
cmake -S . -B build
```

Esse comando prepara o ambiente de compilação.

Agora execute:

```bash
cmake --build build
```

A compilação começou.

Você provavelmente verá várias mensagens aparecendo no terminal. Isso faz parte
do processo.

Dependendo do computador, pode levar algum tempo.

Se tudo funcionar, o interpretador estará disponível dentro da pasta `build`.

## Hora de experimentar

Vamos descobrir se conseguimos executar nosso primeiro código.

Abra um editor de texto e crie um arquivo chamado:

```text
hello.hurtip
```

Salve esse arquivo dentro da pasta `Hurtip`.

Agora escreva:

```hurtip
view("Olá, mundo!")
```

Salve o arquivo e volte ao terminal.

Certifique-se de que ainda está dentro da pasta `Hurtip` e execute:

```bash
./build/hurtip hello.hurtip
```

O resultado esperado é:

```text
Olá, mundo!
```

Se essa mensagem apareceu, você acabou de executar seu primeiro programa escrito
em Hurtip.

Mas não precisamos parar por aqui.

## E se mudarmos alguma coisa?

Abra novamente o arquivo `hello.hurtip`.

Troque a mensagem por qualquer outra coisa.

```hurtip
view("O que mais posso criar?")
```

Salve e execute novamente:

```bash
./build/hurtip hello.hurtip
```

O resultado mudou?

Agora experimente adicionar outra instrução:

```hurtip
view("Primeiro experimento")
view("Explorando a Hurtip")
view("O que acontece agora?")
```

Antes de executar, tente imaginar o que vai aparecer no terminal.

Depois, compare o resultado com o que você imaginou.

Essa é uma maneira de aprender programação: criar uma hipótese, experimentar e
observar o resultado.

## Por que o arquivo termina com .hurtip?

Você provavelmente já encontrou arquivos com extensões como:

- `.txt` para textos.
- `.png` para imagens.
- `.mp3` para áudio.

A extensão `.hurtip` identifica os arquivos de código da linguagem.

Dentro desses arquivos estão as instruções que o interpretador vai ler e
executar.

Você pode escrever código utilizando um editor de texto simples ou um editor
desenvolvido especificamente para programação.

Se quiser utilizar o Visual Studio Code, a Hurtip também possui uma extensão que
ajuda a identificar visualmente os elementos da linguagem.

Dá uma olhada na [extensão para VS Code](../vscode-extension.md).

## A IA pode ajudar você?

Pode, e não precisa esperar até aprender a programar para utilizá-la.

Encontrou um comando que não entende? Uma mensagem estranha? Ficou curioso sobre
alguma parte do código?

Pergunte.

Você pode começar com algo simples:

> Nunca programei antes. O que é um terminal e como posso começar a utilizá-lo
> no Linux?

Ou tentar entender o que acabamos de fazer:

> Estou começando a explorar a linguagem Hurtip. Explique o que acontece quando
> executo os comandos git clone, cmake -S . -B build e cmake --build build.

Se alguma coisa não funcionar:

> Estou tentando compilar a Hurtip e encontrei este erro. Ajude-me a entender o
> que aconteceu antes de sugerir uma solução.

Compartilhe a mensagem de erro, informe qual sistema operacional está utilizando
e forneça a documentação da Hurtip como referência.

A IA pode cometer erros ou sugerir funcionalidades que ainda não existem na
linguagem.

Por isso, questione as respostas e teste o que for sugerido.

Também evite executar comandos que não compreende, principalmente aqueles que
utilizam `sudo`, removem arquivos ou alteram configurações do sistema.

No decorrer deste guia, vamos explorar outras formas de utilizar a inteligência
artificial para aprender e desenvolver projetos.

## Alguma coisa não funcionou?

Isso pode acontecer.

Talvez uma ferramenta não esteja instalada, um arquivo esteja em outra pasta ou
algum comando tenha sido escrito incorretamente.

Antes de tentar novamente, confira:

- Você está dentro da pasta `Hurtip`?
- A compilação terminou sem erros?
- O arquivo foi salvo como `hello.hurtip`?
- O comando foi escrito corretamente?

Leia as mensagens que aparecem no terminal.

Elas podem parecer estranhas no começo, mas geralmente oferecem informações
importantes sobre o problema.

Se ainda tiver dificuldades, consulte a documentação, utilize a IA ou
compartilhe sua dúvida com a comunidade.

## Olha o que você já consegue fazer

Se chegou até aqui, você já teve contato com:

- Código-fonte.
- Linguagens de programação.
- Interpretadores.
- Terminal.
- Git e GitHub.
- Compilação.
- Arquivos `.hurtip`.
- Execução de programas.
- Inteligência artificial como ferramenta de apoio.

Não precisa decorar esses conceitos.

Conforme você continuar explorando, eles começarão a fazer cada vez mais
sentido.

Agora que temos a Hurtip funcionando, podemos começar a construir algumas
coisas.

## Quer explorar mais?

- [Primeiros passos](../getting-started.md)
- [Referência da linguagem](../language-reference.md)
- [Arquitetura da Hurtip](../architecture.md)
- [Extensão para VS Code](../vscode-extension.md)

---

**Etapa anterior:** [Antes de começar, conheça algumas coisas](00-before-starting.md)

**Próxima etapa:** [Vamos criar algo?](02-first-program.md)

[Voltar ao guia](README.md)
