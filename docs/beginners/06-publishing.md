# 06 — Compartilhando o que você criou

Até aqui, exploramos programação, inteligência artificial, investigação de
problemas e desenvolvimento de bibliotecas.

Agora vamos descobrir como compartilhar aquilo que construímos.

Seu primeiro projeto não precisa ser complexo ou perfeito. Ele pode ajudar
outras pessoas, receber sugestões e evoluir com o tempo.

## Por que compartilhar um projeto?

Publicar um projeto permite:

- Registrar seu aprendizado.
- Compartilhar soluções.
- Receber sugestões e contribuições.
- Acompanhar a evolução do código.
- Construir seu portfólio.

Um programa desenvolvido durante um desafio de lógica também pode ser seu
primeiro projeto público.

## Vamos conhecer o Git e o GitHub?

Embora estejam relacionados, Git e GitHub possuem responsabilidades diferentes.

| Ferramenta | Responsabilidade                                 |
| ---------- | ------------------------------------------------ |
| Git        | Registrar e acompanhar alterações nos arquivos.  |
| GitHub     | Hospedar repositórios e facilitar a colaboração. |

Com o Git, podemos acompanhar a evolução de um projeto. Com o GitHub, podemos
compartilhá-lo com outras pessoas.

## Vamos preparar nosso projeto?

Podemos utilizar a biblioteca que desenvolvemos na etapa anterior.

Crie uma cópia independente:

```bash
cp -r my-library ~/my-library

cd ~/my-library
```

Execute esses comandos a partir do diretório que contém `my-library`. Se o
destino já existir, escolha outro nome.

Nossa estrutura poderá ser semelhante a esta:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Você também pode utilizar um programa próprio ou algum projeto desenvolvido
durante a [trilha de lógica de programação](logic/README.md).

## Como apresentar nosso projeto?

O arquivo `README.md` funciona como uma apresentação do projeto.

Ele pode explicar:

- O que o projeto faz.
- Qual problema resolve.
- Como utilizá-lo.
- Quais ferramentas são necessárias.
- Como executar os exemplos e testes.

Não precisa escrever uma documentação enorme. O importante é permitir que outras
pessoas compreendam aquilo que você criou.

## Vamos iniciar nosso repositório?

Dentro do diretório do projeto, execute:

```bash
git init

git status
```

O comando `git init` inicializa um repositório Git.

O comando `git status` permite verificar a situação dos arquivos.

Caso ainda não tenha configurado sua identificação no Git, execute:

```bash
git config user.name "Seu nome"

git config user.email "Seu e-mail"
```

Você também pode utilizar o endereço de e-mail privado disponibilizado pelo
GitHub para evitar expor seu endereço pessoal nos commits.

## Registrando nossa primeira versão

Selecione os arquivos que deseja registrar:

```bash
git add README.md numbers.hurtip main.hurtip tests.hurtip
```

Adapte os nomes conforme os arquivos existentes no seu projeto.

Revise o conteúdo selecionado:

```bash
git diff --staged
```

Agora registre sua primeira versão:

```bash
git commit -m "Initial version of my Hurtip library"
```

Um commit registra um conjunto de alterações no histórico do projeto.

Podemos consultar esse histórico utilizando:

```bash
git log --oneline
```

## Publicando no GitHub

Acesse o [GitHub](https://github.com) e crie um novo repositório.

1. Selecione a opção de criar um repositório.
2. Escolha um nome para seu projeto.
3. Adicione uma descrição, se desejar.
4. Escolha entre um repositório público ou privado.
5. Crie o repositório sem inicializar arquivos adicionais.

Como já temos arquivos no computador, não precisamos criar outro README durante
essa etapa.

Agora conecte seu repositório local ao GitHub:

```bash
git branch -M main

git remote add origin https://github.com/SEU-USUARIO/my-library.git

git push -u origin main
```

Substitua `SEU-USUARIO` e `my-library` pelas informações do seu repositório.

O GitHub poderá solicitar autenticação. Utilize um método de autenticação
compatível, como GitHub CLI, SSH ou um token de acesso.

Após o envio bem-sucedido, seu projeto estará disponível no GitHub.

## E quando modificarmos nosso projeto?

Não precisamos criar outro repositório a cada mudança.

Imagine que adicionamos uma nova função à nossa biblioteca.

Podemos revisar, registrar e enviar essa alteração:

```bash
git status
git diff

git add numbers.hurtip

git diff --staged

git commit -m "feat: add new numeric
```
