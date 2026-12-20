# Histórico de Alterações

Todas as alterações relevantes da Hurtip são documentadas neste arquivo.

Este projeto segue as convenções do
[Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e utiliza o
versionamento semântico.

## [Não lançado]

### Visual Studio Code

- Introdução do Hurtip Origin, tema escuro oficial da Hurtip.
- Adição de 14 snippets para facilitar a escrita de código.
- Autocomplete de 17 palavras reservadas da linguagem.
- Autocomplete das funções internas `view()`, `read()` e `write()`.
- Autocomplete contextual de 47 funções das bibliotecas `math` e `string`.
- Sugestões de bibliotecas nativas durante a utilização da instrução `import`.
- Reconhecimento de aliases de bibliotecas.
- Exibição de assinaturas e descrições de funções nas sugestões.
- Preenchimento de argumentos com campos editáveis.
- Navegação entre argumentos e campos dos snippets utilizando a tecla `Tab`.
- Atualização simultânea das referências à variável de controle no snippet
  `for`.
- Melhorias na indentação automática e nos comentários.
- Aprimoramento do comportamento das sugestões após importações.
- Introdução de uma arquitetura modular para IntelliSense.
- Implementação dos recursos de assistência à escrita utilizando a API nativa
  do Visual Studio Code, sem dependências adicionais de execução.

- Adição de documentação contextual ao passar o mouse sobre o código
  (Hover Documentation).
- Documentação contextual de palavras reservadas, funções internas e
  funções das bibliotecas nativas.
- Introdução do Signature Help para assistência durante chamadas de funções.
- Destaque automático do argumento atualmente selecionado.
- Reconhecimento de chamadas de funções aninhadas.
- Autocomplete de variáveis declaradas pelo programador.
- Autocomplete de funções personalizadas.
- Preenchimento automático de argumentos de funções personalizadas.
- Ampliação da arquitetura modular do IntelliSense.
- Validação automatizada da identificação de chamadas e símbolos.

### Exemplos

- Adição do gerador de ondas senoidais em `examples/wave.hurtip`.
- Geração de uma tabela de ondas com 4.096 amostras por ciclo.
- Demonstração prática das funções `math.sin()` e `math.PI()`.
- Amplitude configurável.
- Exemplo desenvolvido inteiramente em Hurtip, sem dependências externas.

### Identidade visual

- Introdução de uma identidade visual própria para o editor de código.
- Personalização das cores de destaque de sintaxe.
- Utilização da cor `#64FF9A` para constantes numéricas.
- Utilização da cor `#CCFF33` para o destaque sintático das sequências
  `++` e `--`.
- Separação visual das sequências de incremento e decremento dos demais
  operadores aritméticos.
- Personalização das cores da interface, do editor e do terminal integrado.
- Preservação da compatibilidade com o tema de ícones Seti + Hurtip.

### Documentação

- Atualização do README principal com os recursos do ambiente de
  desenvolvimento da Hurtip.
- Documentação do Hurtip Origin e de suas instruções de ativação.
- Documentação dos recursos de IntelliSense.
- Documentação do autocomplete de palavras reservadas e funções internas.
- Documentação do autocomplete contextual das bibliotecas nativas.
- Inclusão de exemplos de utilização de bibliotecas e aliases.
- Documentação dos 14 snippets oficiais da extensão.
- Atualização dos READMEs da extensão em inglês e português brasileiro.
- Criação do histórico de alterações da extensão em português brasileiro.
- Atualização do histórico de alterações da extensão em inglês.
- Integração de links para navegação entre os históricos nos dois idiomas.
- Atualização da documentação técnica da extensão para Visual Studio Code.
- Documentação da arquitetura modular da extensão.
- Documentação das responsabilidades dos componentes de IntelliSense.
- Inclusão de instruções para desenvolvimento, empacotamento e testes locais
  da extensão.
- Documentação das limitações atuais do autocomplete.
- Atualização dos links para a documentação e distribuição da extensão.
- Esclarecimento sobre a independência entre a extensão e o interpretador.

### Educação e aprendizado

- Atualização do guia introdutório de programação.
- Apresentação das ferramentas de assistência à escrita de código.
- Introdução dos recursos de autocomplete e snippets como ferramentas de
  apoio ao aprendizado.
- Atualização da documentação introdutória de lógica de programação.
- Orientações sobre a utilização consciente de ferramentas de assistência
  ao programador.
- Incentivo à compreensão das instruções e sugestões apresentadas pelo editor.
- Preservação do foco no desenvolvimento do raciocínio lógico e da autonomia.
- Manutenção da etapa de lógica de programação sem instalação obrigatória
  de ferramentas.

### Observações

- A extensão possui versionamento independente do interpretador Hurtip.
- As novas funcionalidades estão em preparação para o próximo lançamento
  da extensão.
- O catálogo de bibliotecas utilizado pelo autocomplete é estático e deverá
  acompanhar a evolução das bibliotecas nativas.
- O reconhecimento contextual de importações utiliza expressões regulares.
- O destaque sintático de um operador não implica necessariamente suporte
  à sua execução pelo interpretador.
- As alterações na extensão não modificam o núcleo ou o comportamento
  da linguagem.

O histórico detalhado da extensão está disponível em:

- [English](vscode-extension/CHANGELOG.md)
- [Português brasileiro](vscode-extension/CHANGELOG.pt-BR.md)

## [0.1.0-alpha.3] - 2026-12-06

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

- Funções personalizadas possuem prioridade sobre funções internas durante
  chamadas não qualificadas.
- Compartilhamento da formatação de valores entre as funções internas de entrada
  e saída.
- Infraestrutura de testes com suporte a arquivos de entrada, comparação exata
  da saída e limites de tempo.
- Padronização do comportamento numérico em plataformas compatíveis com
  IEEE 754.
- O operador `/` e as funções `math.div()` e `math.inv()` passaram a permitir
  resultados NaN e infinito em divisões por zero.
- A função `math.sign()` passou a preservar NaN e zeros com sinal.
- Reorganização dos testes matemáticos por categoria.
- Aprimoramento da infraestrutura de comparação numérica.

### Corrigido

- Overflow intermediário e perda de precisão com valores subnormais na função
  `math.logHypot()`.
- Divergências na representação textual de NaN entre plataformas.
- Centralização da formatação numérica, preservando a precisão e os zeros com
  sinal.
- Inconsistências no tratamento da divisão por zero.
- Perda de NaN e do sinal do zero na função `math.sign()`.
- Comparações incorretas de valores muito pequenos na infraestrutura de testes.
- Exemplos de incremento com sintaxe pós-fixada não suportada.
- Inconsistências na validação automatizada de caracteres UTF-8 durante a
  distribuição para Windows.

### Distribuição

- Introdução da distribuição de interpretadores pré-compilados para Linux e
  Windows x64.
- Geração automatizada de pacotes pelo GitHub Actions.
- Distribuição para Windows no formato `.zip`.
- Distribuição para Linux no formato `.tar.gz`.
- Scripts de execução simplificada para ambas as plataformas.
- Inclusão de um programa inicial interativo nos pacotes.
- Inclusão de instruções de utilização em português.
- Inclusão da licença MIT nos pacotes de distribuição.
- Possibilidade de executar programas sem instalar Git, CMake ou compiladores.
- Geração de checksums SHA-256 para verificação de integridade.
- Validação automatizada dos pacotes após a extração.
- Validação explícita da codificação UTF-8 no Windows.
- Compilação e testes obrigatórios antes do empacotamento.
- Publicação manual dos pacotes oficiais.

### Testes e integração contínua

- Ampliação de 82 para 226 testes automatizados.
- Validação multiplataforma em Linux e Windows.
- Compilação automatizada em modo Release.
- Validação do interpretador distribuído nos pacotes.
- Verificação da integridade dos arquivos gerados.
- Validação da entrada interativa e da saída de dados.
- Definição de limites de tempo para execução dos testes de distribuição.
- Aprimoramento dos diagnósticos de falhas durante a validação dos pacotes.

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
- Aprimoramento das orientações para novos colaboradores.

### Educação e aprendizado

- Introdução de um guia de programação voltado a pessoas sem experiência prévia.
- Criação de uma trilha introdutória com oito capítulos.
- Criação de uma trilha de lógica de programação com dez capítulos.
- Desenvolvimento de materiais de aprendizado em português.
- Inclusão de exemplos práticos utilizando a linguagem Hurtip.
- Inclusão de exercícios e desafios de raciocínio lógico.
- Orientações sobre investigação e resolução de erros.
- Orientações sobre criação de programas e bibliotecas.
- Orientações sobre utilização da inteligência artificial como ferramenta de
  apoio ao aprendizado.
- Orientações sobre Git, GitHub e publicação de projetos.
- Incentivo ao aprendizado experimental, independente e colaborativo.
- Integração da documentação com a plataforma Hurtip Learning.
- Sincronização automatizada dos materiais de aprendizado entre os repositórios
  oficiais.

### Comunidade

- Aprimoramento da recepção de novos participantes.
- Orientações para contribuições de pessoas com diferentes níveis de
  experiência.
- Incentivo à colaboração em código, documentação, testes, educação e outras
  áreas do projeto.
- Reconhecimento das contribuições da comunidade.
- Inclusão de suporte ao projeto através do GitHub Sponsors.
- Fortalecimento da proposta de conhecimento livre e aprendizado acessível.

### Segurança

- Configuração de responsáveis pelo código através do `CODEOWNERS`.
- Integração de análise automatizada de segurança com CodeQL.
- Ampliação da análise de segurança para C++, Python e GitHub Actions.
- Fixação das GitHub Actions por SHA completo.
- Aprimoramento das permissões dos workflows.
- Utilização de permissões mínimas necessárias para automações.
- Desativação da persistência de credenciais do checkout.
- Isolamento das credenciais utilizadas na sincronização da documentação.
- Restrição das Actions autorizadas na infraestrutura do projeto.

### Governança

- Definição dos papéis de mantenedores juniores e seniores.
- Registro do primeiro mantenedor júnior.
- Padronização da terminologia utilizada na documentação de governança.
- Aprimoramento dos procedimentos de revisão de código.
- Definição de responsabilidades dos mantenedores.
- Aprimoramento das orientações de colaboração e manutenção do projeto.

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
- Testes de dependências circulares, isolamento, persistência de estado e
  recuperação após falhas nos módulos.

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
- Ícones com fundo transparente nas resoluções de 16, 32, 48, 64, 128 e 256
  pixels.

### Documentação e governança

- Documentação sobre arrays e módulos.
- Atualização da referência da linguagem.
- Organização da documentação técnica.
