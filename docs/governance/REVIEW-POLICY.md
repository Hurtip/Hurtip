# Política de Revisão de Código

Esta política define como as contribuições da Hurtip devem ser analisadas antes
de serem integradas à branch `main`.

O objetivo é manter a qualidade, a estabilidade e a consistência do projeto sem
criar processos desnecessários.

## 1. Processo de revisão

Toda Pull Request destinada à `main` deve ser analisada antes da integração.

A revisão deve considerar:

- Se a alteração atende ao objetivo proposto.
- Se respeita a arquitetura e os padrões da Hurtip.
- Se apresenta erros ou possíveis regressões.
- Se os testes necessários foram adicionados ou atualizados.
- Se a documentação precisa de alterações.

A profundidade da revisão deve ser proporcional à complexidade e ao risco da
contribuição.

## 2. Resultados da revisão

Uma revisão pode resultar em:

- **Approved:** a alteração foi considerada tecnicamente adequada.
- **Changes requested:** existem problemas que precisam ser corrigidos.
- **Commented:** foram registrados comentários ou sugestões sem uma decisão
  formal de aprovação ou solicitação de alterações.

Uma aprovação técnica não garante a integração na `main`.

## 3. Critérios de aprovação

Uma contribuição pode ser aprovada quando:

- Atende ao objetivo proposto.
- Não apresenta problemas conhecidos que comprometam o funcionamento.
- Respeita a arquitetura e as convenções do projeto.
- Possui testes adequados à alteração.
- Não introduz regressões conhecidas.
- Atualiza a documentação quando necessário.

Problemas identificados devem ser explicados com clareza, indicando o que
precisa ser corrigido e, quando possível, o comportamento esperado.

Sugestões opcionais devem ser diferenciadas de problemas que impedem a
aprovação.

## 4. Alterações importantes

Mudanças em componentes centrais da Hurtip exigem atenção adicional,
especialmente em:

- Lexer e Parser.
- AST e Interpreter.
- Sistema de tipos e conversões numéricas.
- Bibliotecas e sistema de módulos.
- Tratamento de erros.
- Compilação e testes.

A revisão deve avaliar possíveis impactos na arquitetura, compatibilidade,
estabilidade e funcionamento da linguagem.

Quando necessário, uma alteração poderá receber avaliações técnicas adicionais.

## 5. Testes e integridade

Sempre que aplicável, as contribuições devem passar por:

- Configuração do CMake.
- Compilação do projeto.
- Execução dos testes automatizados.
- Verificação de possíveis regressões.

Os testes não substituem a revisão humana, e a revisão não substitui os testes.

Alterações relevantes realizadas após uma aprovação devem ser analisadas
novamente.

Nenhuma contribuição deve ser aprovada sem análise adequada ou ter problemas
conhecidos ignorados apenas para acelerar sua integração.

## 6. Divergências técnicas

Divergências devem ser discutidas com base em argumentos técnicos e evidências.

Quando não houver consenso, poderá ser solicitada uma avaliação adicional.

Problemas que afetem a arquitetura, a estabilidade ou o funcionamento da
linguagem devem ser resolvidos antes da integração.

As decisões de autoridade e os limites de responsabilidade seguem o estabelecido
em `GOVERNANCE.md`.

## 7. Documentos relacionados

- [GOVERNANCE.md](../../GOVERNANCE.md) — estrutura de governança, cargos,
  responsabilidades e autoridade da Hurtip.
- [ROLE-PROGRESSION.md](ROLE-PROGRESSION.md) — critérios de progressão e
  requisitos dos níveis de colaboração.

Esta política deve ser interpretada em conjunto com os documentos de governança
da Hurtip.

## 8. Atualizações

Esta política pode ser atualizada conforme a evolução da Hurtip.

As alterações devem ser propostas por Pull Request e avaliadas conforme as
regras de governança do projeto.

A versão vigente deste documento é a referência oficial para as revisões de
código da Hurtip.
