# Não sabe como fazer? Explore com a IA.

Você não precisa saber construir tudo sozinho.

A inteligência artificial pode ajudar você a compreender conceitos, desenvolver
programas, organizar projetos e investigar problemas.

Não sabe como criar uma função, biblioteca, documentação ou ferramenta?

Peça ajuda à IA.

Mas não pare na primeira resposta. Questione, experimente mudanças e acrescente
seu próprio ponto de vista.

## Aprenda a fornecer contexto

A IA não conhece necessariamente seu projeto ou suas necessidades.

Antes de solicitar alguma coisa, explique:

- O que está desenvolvendo.
- Qual problema deseja resolver.
- Quais ferramentas utiliza.
- O que já conseguiu fazer.
- Qual resultado espera alcançar.

Não precisa utilizar termos técnicos que ainda não conhece. Explique com suas
próprias palavras.

## A IA também pode esquecer informações

Durante conversas longas, a IA pode deixar de considerar informações, decisões
ou funcionalidades existentes.

Isso pode acontecer em qualquer ferramenta, dependendo dos seus limites de
contexto e utilização.

Sempre que necessário, relembre:

- O objetivo do projeto.
- As funcionalidades existentes.
- As decisões anteriores.
- A estrutura dos arquivos.
- O que precisa ser preservado.
- O que não deve ser modificado.

Não presuma que a IA se lembra de tudo.

## Sua conversa não é a documentação do projeto

Registre informações importantes dentro do próprio projeto:

| Informação        | O que documentar?                           |
| ----------------- | ------------------------------------------- |
| Propósito         | Qual problema o projeto resolve.            |
| Funcionalidades   | O que já foi implementado.                  |
| Decisões técnicas | Por que determinadas escolhas foram feitas. |
| Limitações        | Problemas conhecidos e recursos ausentes.   |
| Próximas etapas   | O que ainda precisa ser desenvolvido.       |
| Desenvolvimento   | Regras e orientações para colaboradores.    |

Essas informações poderão ser utilizadas em novas conversas, diferentes
ferramentas de IA e por outras pessoas.

O conhecimento do projeto não deve existir apenas dentro de uma conversa.

## Vai atualizar um arquivo? Solicite o conteúdo completo

Ao atualizar um arquivo, a IA pode omitir trechos, remover informações ou
modificar funcionalidades que deveriam ser preservadas.

Quando precisar substituir um arquivo inteiro, solicite sua versão completa.

### Prompt

> Analise o arquivo que vou fornecer e realize as alterações solicitadas.
>
> Preserve as funcionalidades, informações e comentários que não precisam ser
> modificados.
>
> Envie o arquivo completo e atualizado, sem omitir trechos ou utilizar
> comentários como "restante do código permanece igual".
>
> Explique o que foi adicionado, modificado ou removido.
>
> Caso falte alguma informação importante, pergunte antes de tomar uma decisão.

## Revise antes de continuar

Receber um arquivo completo não garante que todas as informações foram
preservadas.

Compare o conteúdo anterior com o novo.

Se estiver utilizando Git:

```bash
git status
git diff
git diff --staged
```

| Comando             | Responsabilidade                                      |
| ------------------- | ----------------------------------------------------- |
| `git status`        | Mostra a situação dos arquivos.                       |
| `git diff`          | Mostra alterações ainda não preparadas para o commit. |
| `git diff --staged` | Mostra alterações preparadas para o commit.           |

### Prompt

> Compare as alterações que vou apresentar. Identifique funcionalidades
> removidas, informações esquecidas e mudanças que não foram solicitadas.
>
> Não modifique nada neste momento. Apenas apresente o resultado da análise.

Revise e teste antes de registrar as alterações.

## Não sabe como desenvolver uma funcionalidade?

Antes de solicitar uma implementação completa, procure compreender o problema.

### Prompt

> Quero desenvolver uma funcionalidade, mas ainda não sei como implementá-la.
>
> Ajude-me a entender o problema, apresente possíveis soluções e explique suas
> diferenças.
>
> Vamos desenvolver e testar uma parte de cada vez, sem criar complexidade
> desnecessária.

Explore também:

- [Como pensar sobre um problema?](logic/01-problem-solving.md).
- [Dividindo problemas em partes menores](logic/07-decomposition.md).

## Já possui um código? Podemos melhorá-lo?

Um código que funciona ainda pode apresentar problemas de organização,
desempenho, segurança ou manutenção.

### Prompt

> Analise meu código e identifique possíveis melhorias de organização,
> legibilidade, desempenho e segurança.
>
> Explique os problemas e apresente alternativas antes de modificar o código.
>
> Preserve o comportamento esperado do programa.

Nem toda sugestão representa uma melhoria.

Compare as possibilidades e teste os resultados.

## Não sabe como criar um README?

Você pode explicar seu projeto com suas próprias palavras e pedir ajuda para
organizar a documentação.

### Prompt

> Estou desenvolvendo um projeto open source. Faça perguntas para compreender
> seu propósito, funcionalidades, utilização e limitações.
>
> Ajude-me a criar um README claro e objetivo. Não invente informações que não
> forneci.

## Não sabe como registrar um commit?

Apresente as alterações realizadas:

```bash
git status
git diff
git diff --staged
```

Você pode pedir para a IA sugerir mensagens e preparar os comandos necessários.

### Prompt

> Analise as alterações apresentadas e sugira uma mensagem de commit em inglês
> utilizando Conventional Commits.
>
> Prepare os comandos completos para adicionar os arquivos necessários e
> realizar o commit.
>
> Caso existam alterações com objetivos diferentes, organize-as em commits
> separados.
>
> Explique brevemente cada comando e não inclua arquivos que não fazem parte das
> alterações.

Exemplo:

```bash
git add README.md
git commit -m "docs: improve project documentation"
```

Para enviar os commits ao repositório remoto, quando a branch já estiver
configurada:

```bash
git push
```

Na Hurtip, adotamos mensagens de commit em inglês como convenção de
desenvolvimento.

Antes de executar os comandos, confira os arquivos, a mensagem e a branch atual.

Evite utilizar `git add .` sem verificar quais arquivos serão adicionados.

## Não sabe como criar uma Issue?

Explique o problema ou a ideia com suas próprias palavras.

### Prompt

> Encontrei um problema ou tive uma ideia para um projeto open source.
>
> Ajude-me a organizar essas informações em uma Issue objetiva, sem inventar
> informações que não forneci.

Antes de publicar, verifique se já existe uma Issue semelhante.

## Não sabe como descrever um Pull Request?

Apresente as alterações, sua motivação e os testes realizados.

### Prompt

> Analise minhas alterações e ajude-me a escrever a descrição de um Pull
> Request.
>
> Explique o que foi modificado, por que foi necessário e como podemos verificar
> seu funcionamento.
>
> Não invente testes ou resultados.

[Aprenda mais sobre colaboração](07-contributing.md).

## Podemos facilitar tarefas pelo terminal?

Podemos utilizar a IA para preparar comandos e facilitar tarefas repetitivas.

| Tarefa       | Possibilidades                              |
| ------------ | ------------------------------------------- |
| Arquivos     | Criar arquivos e diretórios.                |
| Ambiente     | Instalar ferramentas e dependências.        |
| Compilação   | Preparar e compilar projetos.               |
| Testes       | Executar verificações.                      |
| Git          | Criar branches e registrar commits.         |
| GitHub       | Enviar alterações e preparar contribuições. |
| Documentação | Organizar arquivos e exemplos.              |

### Prompt

> Preciso realizar uma tarefa pelo terminal.
>
> Prepare os comandos completos, prontos para copiar e executar, considerando
> meu sistema operacional e as ferramentas utilizadas.
>
> Explique o que cada comando faz e informe possíveis riscos antes da execução.

Não precisamos memorizar todos os comandos, mas precisamos compreender o que
estamos executando.

Utilize o tempo economizado para aprender, experimentar e desenvolver suas
ideias.

## A IA conhece a Hurtip?

Não necessariamente.

A Hurtip é experimental e está em desenvolvimento. Uma IA pode sugerir funções,
bibliotecas ou recursos que ainda não existem.

Forneça a documentação oficial como referência:

- [Repositório da Hurtip](https://github.com/Hurtip/Hurtip).
- [Primeiros passos](../getting-started.md).
- [Referência da linguagem](../language-reference.md).
- [Recursos implementados](../features.md).
- [Sistema de módulos e bibliotecas](../modules.md).

### Prompt

> Estou desenvolvendo um projeto utilizando a Hurtip, uma linguagem de
> programação experimental.
>
> Utilize a documentação fornecida como referência para compreender sua sintaxe
> e funcionalidades.
>
> Não invente recursos que não estejam documentados.
>
> Caso algum recurso necessário ainda não exista, explique a limitação e
> apresente alternativas.

Consulte a documentação e teste os códigos apresentados.

## Antes de compartilhar informações

Alguns cuidados são importantes:

- Não compartilhe senhas, tokens ou chaves privadas.
- Remova informações pessoais e confidenciais dos códigos e registros.
- Não execute comandos que desconhece.
- Tenha cuidado com comandos que removem arquivos ou utilizam privilégios
  administrativos.
- Revise alterações antes de publicá-las.
- Não declare que um teste foi executado quando isso não aconteceu.

A IA pode ajudar, mas também pode cometer erros.

## Continue aprendendo

| Quero aprender sobre...      | Onde explorar?                                           |
| ---------------------------- | -------------------------------------------------------- |
| Lógica de programação        | [Trilha de lógica](logic/README.md)                      |
| Desenvolvimento de programas | [Vamos criar algo?](02-first-program.md)                 |
| Aprendizado com IA           | [Aprendendo e criando com IA](03-learning-with-ai.md)    |
| Investigação de erros        | [E quando o código não funciona?](04-debugging.md)       |
| Bibliotecas                  | [Criando código reutilizável](05-first-library.md)       |
| Publicação de projetos       | [Compartilhando o que você criou](06-publishing.md)      |
| Colaboração                  | [Você também pode fazer parte disso](07-contributing.md) |

## A decisão continua sendo sua

Você pode pedir para a IA criar, corrigir, explicar, organizar e sugerir
melhorias.

Também pode discordar, questionar e experimentar outras abordagens.

Não existe apenas uma maneira de resolver um problema.

Seu
