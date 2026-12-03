# Histórico de Alterações

Todas as alterações relevantes da Hurtip são documentadas neste arquivo.

Este projeto segue as convenções do
[Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e utiliza o
versionamento semântico.

## [0.1.0-alpha.3] - Não publicado

### Adicionado

- Função interna `read()` para entrada interativa de dados.
- Função interna `write()` para saída sem quebra de linha.
- Suporte a Function Shadowing na resolução de funções.
- Testes automatizados de entrada e saída de dados.
- Testes de disponibilidade imediata da saída.
- Testes específicos de resolução de funções.

- Ampliação da cobertura de testes da biblioteca matemática.
- Testes de casos extremos envolvendo NaN, infinito e zeros com sinal.
- Testes de overflow, underflow e valores subnormais.
- Testes independentes para operadores nativos.
- Testes unitários para o comparador numérico.
- Teste de representação textual de valores numéricos.

### Alterado

- Funções personalizadas possuem prioridade sobre funções
  internas durante chamadas não qualificadas.
- Compartilhamento da formatação de valores entre as
  funções internas de entrada e saída.
- Infraestrutura de testes com suporte a arquivos de entrada,
  comparação exata da saída e limites de tempo.

- Padronização do comportamento numérico em plataformas compatíveis
  com IEEE 754.
- O operador `/` e as funções `math.div()` e `math.inv()` passaram
  a permitir resultados NaN e infinito em divisões por zero.
- A função `math.sign()` passou a preservar NaN e zeros com sinal.
- Reorganização dos testes matemáticos por categoria.
- Aprimoramento da infraestrutura de comparação numérica.

### Corrigido

- Overflow intermediário e perda de precisão com valores
  subnormais na função `math.logHypot()`.
- Divergências na representação textual de NaN entre plataformas.
- Centralização da formatação numérica, preservando a precisão
  e os zeros com sinal.
- Inconsistências no tratamento da divisão por zero.
- Perda de NaN e do sinal do zero na função `math.sign()`.
- Comparações incorretas de valores muito pequenos na infraestrutura
  de testes.
- Exemplos de incremento com sintaxe pós-fixada não suportada.

### Documentação

- Documentação das funções internas `read()` e `write()`.
- Exemplos de programas interativos.
- Documentação das regras de Function Shadowing.
- Propostas técnicas de Console I/O e resolução de funções.
- Atualização da documentação da arquitetura e dos testes.

- Ampliação da referência da biblioteca matemática.
- Documentação dos valores numéricos especiais e limites de precisão.
- Atualização da referência da linguagem e dos operadores.
- Atualização da documentação dos testes.
- Registro da evolução técnica da revisão do Pull Request #8.

## [0.1.0-alpha.2] - Segundo lançamento público

### Adicionado

- Suporte a arrays.
- Suporte à utilização de arrays em funções.
- Estrutura de repetição `for`.
- Operador de incremento prefixado `++`.
- Ambientes persistentes nos módulos.
- Biblioteca nativa `string` para manipulação de textos.
- Integração da biblioteca `string` ao sistema de importação.
- Novos exemplos de utilização da linguagem.

### Alterado

- Evolução do Lexer, Parser, AST e Interpreter.
- Melhorias no gerenciamento dos ambientes dos módulos.
- Melhorias na organização e manutenção do código-fonte.
- Ampliação da cobertura de testes automatizados.
- Testes de dependências circulares, isolamento, persistência de
  estado e recuperação após falhas nos módulos.

### Visual Studio Code

- Atualização da extensão para a versão `0.2.1`.
- Realce de sintaxe para arquivos `.hurtip`.
- Configuração da linguagem Hurtip.
- Tema de ícones de arquivos Seti + Hurtip.
- Suporte ao Visual Studio Code 1.80.0 e versões posteriores.
- Distribuição da extensão no VS Code Marketplace.
- Documentação e histórico de alterações próprios da extensão.

### Identidade visual

- Nova identidade visual oficial da Hurtip.
- Ícones personalizados para arquivos `.hurtip`, extensão e Marketplace.
- Suporte a temas claros e escuros.
- Ícones com fundo transparente nas resoluções de 16, 32, 48,
  64, 128 e 256 pixels.

### Documentação e governança

- Documentação sobre arrays e módulos.
- Atualização da referência da linguagem.
- Organização da documentação técnica.
- Estruturação dos procedimentos de governança, colaboração
  e revisão de código.

## [0.1.0-alpha.1] - Primeiro lançamento público

### Adicionado

- Arquitetura composta por Lexer, Parser, AST e Interpreter.
- Declaração e atribuição de variáveis utilizando `create`.
- Suporte a strings, números e valores booleanos.
- Operadores aritméticos, relacionais e lógicos.
- Estruturas condicionais com `if` e `else`.
- Loops `while` com suporte a `break` e `continue`.
- Funções, parâmetros, retornos e recursividade.
- Gerenciamento de escopos.
- Sistema de carregamento de módulos utilizando `load`.
- Sistema de importação de bibliotecas nativas utilizando `import`.
- Biblioteca nativa `math`, com a função `math.sum()`.
- Diagnósticos iniciais de erros.
- Extensão experimental para Visual Studio Code.

### Tecnologias

- C++17.
- CMake para configuração e compilação.
- GCC / G++ como compiladores.
- CTest para execução de testes automatizados.

### Observações

- Esta é a primeira versão pública experimental da Hurtip.
- A linguagem ainda está em desenvolvimento ativo.
- Funcionalidades, sintaxe e interfaces podem sofrer alterações em versões
  futuras.
