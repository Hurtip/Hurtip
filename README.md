# Hurtip

**Uma linguagem de programação experimental, simples e intuitiva, desenvolvida
em C++.**

A Hurtip é uma linguagem de programação de código aberto que busca tornar a
programação mais acessível, reduzir a complexidade desnecessária e explorar
novas possibilidades para o desenvolvimento de aplicações, sistemas e
dispositivos embarcados.

Atualmente, possui um interpretador funcional desenvolvido em C++17, com Lexer,
Parser, AST e Interpreter.

## Nunca programou antes?

Tem curiosidade sobre programação, vontade de criar algo ou simplesmente quer
descobrir como as coisas funcionam?

Você não precisa ter experiência, nem mesmo uma ideia definida para começar. As
ideias também podem surgir durante o aprendizado.

Com a Hurtip, você pode aprender programação enquanto experimenta, desenvolve
pequenos projetos e utiliza a inteligência artificial como ferramenta de apoio.

Criamos um guia passo a passo para ajudar você a explorar a programação,
desenvolver seus primeiros projetos e, se quiser, compartilhá-los com a
comunidade.

[Comece do zero com a Hurtip](docs/beginners/README.md).

## Recursos

- Variáveis, expressões e operadores.
- Estruturas de controle.
- Funções, recursividade e escopos.
- Arrays.
- Sistema de módulos e bibliotecas nativas.
- Entrada e saída interativa.
- Function Shadowing.

Consulte os [recursos implementados](docs/features.md) para conhecer as
funcionalidades disponíveis, suas limitações e os recursos ainda não
implementados.

## Exemplo de contribuição

A biblioteca nativa `math` foi desenvolvida e aprimorada pelo colaborador
[@J9OOOO](https://github.com/J9OOOO), expandindo os recursos matemáticos
disponíveis na linguagem.

- [Biblioteca Math — Pull Request #8](https://github.com/Hurtip/Hurtip/pull/8)

Tem alguma ideia de biblioteca, ferramenta ou funcionalidade? A Hurtip está
aberta a novas ideias, experimentações e contribuições. Você também pode fazer
parte desse desenvolvimento.

## Reconhecimento da comunidade

A Hurtip reconhece as pessoas que dedicam seu tempo, conhecimento e criatividade
à construção coletiva do projeto.

O Hurtip Recognition é nosso sistema oficial de reconhecimento.

| Reconhecimento | Distinções             | Propósito                                 |
| -------------- | ---------------------- | ----------------------------------------- |
| Learning       | Prata                  | Aplicação prática do conhecimento.        |
| Legado         | Prata, Ouro e Diamante | Impacto das contribuições para o projeto. |
| Gênese         | Edição única           | Primeira contribuição externa da Hurtip.  |

Todos os reconhecimentos são gratuitos, possuem registro público e mecanismos de
verificação de integridade.

- [Hurtip Recognition](https://github.com/Hurtip/recognition)
- [Política de reconhecimento](https://github.com/Hurtip/recognition/blob/main/POLICY.md)
- [Plataforma oficial de verificação](https://hurtip.github.io/recognition/)

## Ecossistema

Projetos experimentais que exploram novas possibilidades para a Hurtip:

| Projeto                                    | Descrição                                                       |
| ------------------------------------------ | --------------------------------------------------------------- |
| [Vector](https://github.com/Hurtip/vector) | Biblioteca experimental para operações matemáticas com vetores. |
| [Path](https://github.com/Hurtip/path)     | Projeto experimental desenvolvido na própria linguagem Hurtip.  |

Novas bibliotecas, ferramentas e projetos são bem-vindos, dentro ou fora da
organização Hurtip.

## Ambiente de desenvolvimento

A Hurtip possui uma extensão oficial para o Visual Studio Code,
desenvolvida para facilitar a escrita de código e melhorar a
experiência de desenvolvimento.

### Hurtip Origin

Tema escuro oficial da Hurtip, com identidade visual própria,
destaque de sintaxe personalizado e cores específicas para
diferentes elementos da linguagem.

### Hurtip IntelliSense

- Autocomplete de palavras reservadas e funções internas.
- Autocomplete contextual das bibliotecas `math` e `string`.
- Sugestões para 47 funções das bibliotecas nativas.
- Reconhecimento de aliases de bibliotecas.
- Assinaturas e descrições de funções nas sugestões.
- Preenchimento de argumentos com campos editáveis.
- Documentação contextual ao passar o mouse sobre o código (Hover).
- Assistência de parâmetros durante chamadas de funções (Signature Help).
- Autocomplete de variáveis declaradas pelo programador.
- Autocomplete de funções personalizadas.
- Preenchimento automático de argumentos de funções personalizadas.
- 14 snippets para estruturas comuns de programação.
- Indentação e fechamento automático de delimitadores.

Esses recursos auxiliam tanto iniciantes quanto desenvolvedores
experientes durante a criação de programas.

A extensão oferece suporte à edição de código e não substitui
o interpretador da linguagem.

- [Documentação em português](vscode-extension/README.pt-BR.md)
- [Documentação em inglês](vscode-extension/README.md)
- [Histórico de alterações](vscode-extension/CHANGELOG.pt-BR.md)
- [Visual Studio Code Marketplace](https://marketplace.visualstudio.com/items?itemName=hurtip.hurtip-language)

## Documentação

- [Guia para iniciantes](docs/beginners/README.md)
- [Primeiros passos](docs/getting-started.md)
- [Recursos implementados](docs/features.md)
- [Referência da linguagem](docs/language-reference.md)
- [Entrada e saída de dados](docs/features/console-io.md)
- [Arrays](docs/arrays.md)
- [Sistema de módulos e bibliotecas](docs/modules.md)
- [Arquitetura](docs/architecture.md)
- [Diagnósticos](docs/diagnostics.md)
- [Testes](docs/testing.md)
- [Extensão para VS Code](docs/vscode-extension.md)

## Governança e colaboração

A Hurtip é desenvolvida de forma colaborativa. As contribuições são realizadas
por Pull Requests e seguem os procedimentos definidos pelo projeto.

- [Governança](GOVERNANCE.md)
- [Progressão de funções](docs/governance/ROLE-PROGRESSION.md)
- [Política de revisão](docs/governance/REVIEW-POLICY.md)

## Tecnologias

C++17, CMake, GCC/G++, CTest e Visual Studio Code.

## Apoie o desenvolvimento

Se você gosta da Hurtip e deseja apoiar meu trabalho no desenvolvimento da
linguagem, considere se tornar um patrocinador.

[![GitHub Sponsors](https://img.shields.io/badge/Sponsor-GitHub-ea4aaa?logo=githubsponsors&logoColor=white)](https://github.com/sponsors/joao01020)

## Licença

Distribuído sob a licença [MIT](LICENSE).

Isso significa que você pode utilizar, estudar, modificar e distribuir o código,
inclusive para fins comerciais, desde que preserve os avisos de direitos
autorais e de licença.

Sinta-se à vontade para explorar o código, criar suas próprias versões,
desenvolver bibliotecas e contribuir com o projeto. Você não precisa ser um
desenvolvedor experiente para participar.
