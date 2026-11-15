# Graviton — Especificação do Projeto de Software

**Repositório:** `joaobtsl/Graviton`  
**Documento:** Especificação do Projeto de Software  
**Versão:** 0.2.0  
**Estado:** Em desenvolvimento — referência para implementação  
**Atualização:** 15/11/2026  
**Linguagem:** C++20

---

## 1. Objetivo

Este documento estabelece o escopo, os requisitos, as restrições técnicas, o modelo físico, as diretrizes de arquitetura, as etapas de desenvolvimento e os critérios de verificação do **Graviton**.

O Graviton é um laboratório de simulação gravitacional bidimensional. Seu objetivo é permitir a observação e a experimentação de fenômenos gravitacionais, além de servir como projeto de aprendizado e aplicação de C++, métodos numéricos e engenharia de software.

A especificação define o comportamento esperado do projeto. Detalhes de implementação podem evoluir, desde que as mudanças relevantes de escopo, comportamento e premissas sejam registradas neste documento.

## 2. Problema

A interação gravitacional entre dois corpos é simples de descrever matematicamente, mas sistemas com vários corpos em movimento tornam a análise intuitiva e a previsão de comportamento mais difíceis.

O Graviton deverá permitir definir corpos e condições iniciais, evoluir o sistema sob gravitação newtoniana e examinar resultados como trajetórias, órbitas e colisões.

Em etapas posteriores, o usuário poderá variar parâmetros físicos e métodos numéricos para comparar seus efeitos. O objetivo não é apenas produzir uma animação, mas disponibilizar um ambiente de experimentação.

## 3. Diretriz de desenvolvimento

A ordem de prioridades do projeto é:

**Correção → Mensuração → Visualização → Flexibilidade → Desempenho**

A implementação começa com um núcleo físico pequeno, verificável e independente de interface gráfica. Novas abstrações e otimizações serão introduzidas quando houver necessidade concreta, não apenas por antecipação de funcionalidades futuras.

## 4. Escopo

### 4.1. Funcionalidades previstas

O escopo do projeto inclui:

- simulação em duas dimensões;
- gravitação newtoniana e interação entre N corpos;
- movimento orbital resultante das condições iniciais;
- corpos com massa, raio, posição e velocidade;
- detecção de colisões e fusão perfeitamente inelástica;
- cálculo do centro de massa do sistema;
- armazenamento de histórico de posições para trajetórias;
- suavização gravitacional (*softening*) configurável;
- corpos fixos que continuam exercendo gravidade;
- influência gravitacional externa opcional;
- geração procedural de cenários em etapa posterior;
- configuração de parâmetros e efeitos físicos;
- comparação entre métodos de integração numérica;
- visualização gráfica após a implementação do núcleo;
- experimentos posteriores com `float`, SIMD e multithreading.

### 4.2. Fora do escopo inicial

Não fazem parte do escopo inicial:

- simulação tridimensional;
- relatividade geral ou especial;
- fluidos, atmosferas e eletromagnetismo;
- deformação de corpos e fragmentação realista;
- simulação astrofísica de alta fidelidade.

Essas limitações são deliberadas: o núcleo newtoniano bidimensional deve estar correto e compreendido antes de qualquer ampliação física.

## 5. Definições

| Termo | Definição no projeto |
|---|---|
| Corpo | Entidade simulada com massa, raio, posição e velocidade. |
| N corpos | Sistema de múltiplos corpos com interações gravitacionais mútuas. |
| Corpo fixo | Corpo que exerce gravidade, mas não tem seu estado alterado pelas forças simuladas. |
| Integrador | Método numérico utilizado para atualizar o estado dos corpos ao longo do tempo. |
| Softening | Modificação do cálculo gravitacional em pequenas distâncias para atenuar singularidades ou acelerações extremas. |
| Fusão | Colisão perfeitamente inelástica na qual dois corpos passam a formar um só. |
| Núcleo | Código de física e simulação, independente da interface gráfica. |

## 6. Requisitos funcionais

Os identificadores abaixo serão mantidos para permitir a associação entre implementação, documentação e testes.

**FR-001 — Estado bidimensional**  
Representar posição, velocidade e aceleração em duas dimensões.

**FR-002 — Propriedades dos corpos**  
Representar, no mínimo, massa, raio, posição, velocidade, estado necessário à atualização do movimento e condição de corpo fixo ou móvel.

**FR-003 — Simulação de N corpos**  
Suportar uma quantidade arbitrária de corpos ativos, limitada pelos recursos computacionais disponíveis.

**FR-004 — Gravitação newtoniana**  
Calcular a aceleração gravitacional resultante das contribuições dos demais corpos aplicáveis a cada corpo móvel.

**FR-005 — Evolução temporal**  
Atualizar o estado físico do sistema em passos discretos de tempo, por meio de integração numérica.

**FR-006 — Integração de Euler**  
Implementar Euler como primeiro método de integração. Sua escolha é didática e não impede a adoção posterior de métodos mais adequados.

**FR-007 — Corpos fixos**  
Permitir que um corpo exerça gravidade sem se deslocar em resposta às forças simuladas.

**FR-008 — Detecção de colisões**  
Detectar colisões a partir das posições e dos raios físicos dos corpos.

**FR-009 — Fusão perfeitamente inelástica**  
Permitir a substituição de dois corpos em colisão por um único corpo, conservando a massa total e o momento linear, dentro dos limites do erro de ponto flutuante.

**FR-010 — Centro de massa**  
Calcular o centro de massa dos corpos do sistema.

**FR-011 — Histórico de trajetórias**  
Manter dados históricos de posição suficientes para permitir a visualização posterior de trajetórias.

**FR-012 — Softening gravitacional**  
Permitir configurar e desativar a suavização gravitacional, de modo que diferentes comportamentos possam ser comparados.

**FR-013 — Gravidade externa**  
Permitir, em uma etapa posterior, a aplicação opcional de influências gravitacionais externas às interações usuais entre os corpos.

**FR-014 — Geração procedural**  
Permitir, em uma etapa posterior, a geração procedural de corpos ou condições iniciais.

**FR-015 — Efeitos configuráveis**  
Permitir ativar ou desativar efeitos físicos suportados quando isso fizer sentido para a experimentação.

**FR-016 — Parâmetros configuráveis**  
Permitir alterar parâmetros relevantes da simulação sem modificar o código-fonte do núcleo físico.

**FR-017 — Modelos numéricos substituíveis**  
Quando houver mais de uma implementação concreta, permitir a seleção e a comparação de integradores e, quando apropriado, de outros modelos físicos.

## 7. Requisitos não funcionais

**NFR-001 — Padrão da linguagem**  
Utilizar C++20, exigido pelo sistema de build.

**NFR-002 — Unidades físicas**  
Utilizar internamente o Sistema Internacional de Unidades (SI), incluindo metros, quilogramas e segundos. Conversões para exibição poderão ser feitas em uma camada de apresentação.

**NFR-003 — Precisão principal**  
Utilizar `double` como tipo principal de ponto flutuante.

**NFR-004 — Experimentos com precisão reduzida**  
Permitir, futuramente, a comparação experimental com `float`, avaliando erro numérico, tempo de execução e memória. `float` não substitui `double` como referência sem justificativa e medição.

**NFR-005 — Independência da interface**  
O núcleo físico deverá funcionar e ser verificável sem interface gráfica.

**NFR-006 — Correção antes de otimização**  
Priorizar comportamento compreensível e verificável nas primeiras etapas.

**NFR-007 — Abstração justificada**  
Evitar hierarquias e interfaces genéricas criadas apenas para possibilidades futuras. Generalizar quando houver implementações concretas ou duplicação que justifiquem isso.

**NFR-008 — Evolução de desempenho**  
Investigar SIMD e multithreading somente após estabelecer a correção do núcleo e identificar gargalos por medição.

**NFR-009 — Sistema de build**  
Utilizar CMake com Ninja e manter suporte de compilação a GCC (MinGW-w64) e MSVC no Windows. As configurações compartilhadas contemplam Debug e Release para ambos os compiladores, por meio de `CMakePresets.json`. Arquivos gerados pela compilação não deverão ser versionados.

**NFR-010 — Política inicial de compilação**  
Manter avisos de compilação rigorosos para GCC e MSVC. Na configuração de referência, não tratar todos os avisos como erros nem habilitar, por padrão, otimizações como `-ffast-math`, `-march=native` ou LTO. Experimentos futuros com essas opções deverão ser explícitos e avaliados quanto a desempenho, portabilidade e comportamento numérico.

## 8. Modelo físico

### 8.1. Gravitação

O modelo de referência é a gravitação clássica de Newton. Para dois corpos de massas m₁ e m₂, separados por uma distância r, o módulo da força gravitacional é:

```text
F = G · m₁ · m₂ / r²
```

A força atua na direção da linha que liga os corpos. O cálculo da aceleração resulta da força e da massa do corpo acelerado.

### 8.2. Interação entre N corpos

A aceleração de cada corpo móvel deverá considerar as contribuições gravitacionais dos demais corpos aplicáveis. A forma de acumular essas contribuições deverá ser consistente com o integrador utilizado.

### 8.3. Órbitas

Órbitas não serão efeitos programados separadamente. Elas deverão surgir da gravitação, das condições iniciais e da evolução numérica do sistema.

### 8.4. Colisões e fusão

Na fusão perfeitamente inelástica:

- as massas dos corpos envolvidos são somadas;
- o momento linear total é conservado;
- a velocidade final é calculada pela conservação do momento linear.

A regra para determinar o raio do corpo resultante permanece em aberto e deverá ser documentada antes da conclusão dessa funcionalidade.

### 8.5. Softening

A suavização gravitacional deverá ser opcional e configurável. Sua equação e seu valor padrão ainda não estão definidos; serão estabelecidos quando a funcionalidade for implementada.

## 9. Modelo numérico

### 9.1. Tempo

A simulação evolui por passos discretos de duração Δt. O tamanho do passo é um parâmetro da simulação e influencia diretamente o erro numérico e a estabilidade.

### 9.2. Integração inicial

Euler será o primeiro integrador, por permitir compreender diretamente as atualizações de posição e velocidade.

Em etapa posterior, será implementado ao menos um segundo integrador para comparação dos resultados numéricos.

### 9.3. Precisão e comparação

`double` será a referência. Experimentos posteriores poderão medir diferenças de precisão, desempenho e memória ao utilizar `float`.

A aparência visual de uma trajetória, isoladamente, não será considerada evidência suficiente de correção numérica.

## 10. Diretrizes de arquitetura

As responsabilidades abaixo são **conceituais**. Não exigem uma hierarquia de classes nem uma divisão imediata em diversos arquivos.

A implementação inicial poderá utilizar `struct`s, funções livres e organização direta do código. Recursos mais elaborados de C++ serão adotados quando contribuírem efetivamente para a clareza, a segurança ou a manutenção.

### 10.1. Vector2

Representa grandezas bidimensionais, como posição, deslocamento, velocidade e aceleração. Deverá oferecer as operações vetoriais necessárias ao núcleo.

### 10.2. Body

Representa o estado físico de um corpo. Sua responsabilidade principal é armazenar esse estado, não controlar sozinho a simulação.

### 10.3. Simulação

Mantém ou coordena a coleção de corpos e a progressão do tempo simulado.

### 10.4. Gravitação

Calcula ou coordena as interações gravitacionais. A implementação inicial poderá ser direta, sem uma hierarquia abstrata de modelos de força.

### 10.5. Integração numérica

Atualiza o estado físico ao longo do tempo. Uma interface comum só deverá ser introduzida quando houver mais de um integrador concreto e isso trouxer benefício real.

### 10.6. Colisões

Detecta a sobreposição física e aplica a resposta selecionada, inicialmente a fusão perfeitamente inelástica.

### 10.7. Diagnósticos

Reúne cálculos derivados úteis à análise, como centro de massa e futuras medidas de comportamento numérico.

### 10.8. Histórico

Armazena posições anteriores necessárias à futura visualização de trajetórias. A política de armazenamento será definida quando implementada.

### 10.9. Interface gráfica

Será uma camada separada. Poderá consultar e controlar o núcleo, mas o núcleo não poderá depender dela.

O framework gráfico ainda não foi escolhido.

## 11. Etapas de implementação

A sequência abaixo descreve entregas progressivas, não uma obrigação de projetar a arquitetura final desde o início.

### V0 — Núcleo físico mínimo

Implementar, nesta ordem:

1. `Vector2`;
2. `Body`;
3. cenário com dois corpos;
4. interação gravitacional newtoniana;
5. cálculo da aceleração;
6. integração de Euler;
7. verificação dos resultados.

A V0 poderá manter uma organização simples de arquivos, inclusive concentrando código inicial quando isso facilitar o aprendizado e a verificação. A separação em módulos deverá acompanhar a necessidade real.

**Critério de conclusão:** demonstrar e verificar a evolução física básica de dois corpos, sem depender de interface gráfica.

### V1 — Simulação de múltiplos corpos

Ampliar o núcleo com os recursos necessários de:

- interação entre N corpos;
- corpos fixos;
- centro de massa;
- detecção de colisões;
- fusão perfeitamente inelástica;
- histórico de trajetórias;
- softening configurável.

### V2 — Visualização

Adicionar interface gráfica mantendo o núcleo independente da apresentação.

A interface exibirá estados calculados pela simulação e não implementará regras físicas próprias.

### V3 — Laboratório configurável

Permitir alterar parâmetros, selecionar efeitos disponíveis e comparar métodos numéricos.

Adicionar um segundo integrador e, conforme a necessidade, gravidade externa e geração procedural. Generalizar a arquitetura apenas onde existirem implementações concretas que justifiquem essa mudança.

### V4 — Experimentos de desempenho

Após assegurar correção e observabilidade:

- comparar `double` e `float`;
- identificar gargalos por perfilamento;
- avaliar SIMD;
- avaliar multithreading.

O desempenho deverá ser medido antes e depois de cada otimização relevante.

## 12. Verificação e critérios de aceitação

Uma funcionalidade não será considerada correta apenas por gerar uma animação plausível.

**12.1. Operações vetoriais**  
As operações de `Vector2` deverão produzir resultados matematicamente esperados, respeitando tolerâncias apropriadas de ponto flutuante.

**12.2. Gravitação entre dois corpos**  
A direção e o módulo da força ou aceleração deverão concordar com a equação newtoniana adotada.

**12.3. Corpos fixos**  
Um corpo fixo deverá permanecer imóvel e continuar exercendo a influência gravitacional prevista.

**12.4. Conservação na fusão**  
A fusão deverá conservar massa e momento linear dentro de tolerâncias numéricas justificadas.

**12.5. Centro de massa**  
Configurações conhecidas deverão produzir valores compatíveis com os resultados analíticos.

**12.6. Comparação entre integradores**  
Quando houver um segundo integrador, diferenças de erro e comportamento deverão poder ser observadas e analisadas.

Sempre que possível, essas verificações deverão ser automatizadas e executáveis sem interface gráfica. O framework de testes ainda não está definido.

## 13. Princípios de projeto

1. **Física antes da interface.** A apresentação não determina as regras físicas.
2. **Núcleo independente.** A simulação deve funcionar sem GUI.
3. **Simplicidade inicial.** Começar com soluções concretas e compreensíveis.
4. **Abstração quando necessária.** Generalizar a partir de casos reais.
5. **Medição antes da otimização.** Alterações de desempenho exigem evidências.
6. **Comportamento verificável.** Resultados devem poder ser confrontados com referências matemáticas ou testes.
7. **Configuração com finalidade.** Parâmetros e opções devem servir à experimentação.

## 14. Decisões em aberto

As decisões abaixo ainda não foram tomadas e não devem ser presumidas pela implementação:

- equação e valor padrão de softening;
- regra de cálculo do raio após uma fusão;
- representação da gravidade externa;
- distribuições e controles da geração procedural;
- política de armazenamento de trajetórias;
- segundo método de integração;
- framework de interface gráfica;
- framework de testes;
- formato futuro de configuração ou persistência de cenários.

**Decisão encerrada:** o sistema de build é CMake + Ninja, com suporte inicial a GCC e MSVC e perfis Debug/Release. Essa definição substitui a pendência registrada na versão 0.1.0.

## 15. Controle de alterações

Este documento é uma referência evolutiva, não um contrato imutável.

Atualizações são necessárias quando houver mudanças em:

- escopo ou comportamento observável;
- premissas físicas ou numéricas;
- requisitos;
- limites entre núcleo e interface;
- decisões técnicas explicitamente registradas.

Detalhes locais de implementação que não afetem esses pontos não exigem alteração da especificação.

### Histórico

| Versão | Data | Alterações |
|---|---|---|
| 0.1.0 | 17/08/2026 | Especificação inicial do projeto. |
| 0.2.0 | 15/11/2026 | Revisão em português; registro do sistema de build, política inicial de compilação, diretrizes de implementação incremental e verificação independente da GUI. |

## 16. Resumo das decisões

| Área | Definição |
|---|---|
| Produto | Laboratório de simulação gravitacional |
| Linguagem | C++20 |
| Dimensões | 2D |
| Modelo físico | Gravitação newtoniana |
| Interações | N corpos |
| Unidades | SI |
| Precisão principal | `double` |
| Integrador inicial | Euler |
| Corpos | Massa, raio e estado dinâmico |
| Colisões | Detecção e fusão perfeitamente inelástica |
| Softening | Configurável e desativável |
| Corpos fixos | Previstos |
| Gravidade externa | Prevista |
| Geração procedural | Prevista |
| Trajetórias | Histórico previsto no núcleo |
| Interface gráfica | Posterior ao núcleo; framework em aberto |
| Dependência do núcleo em relação à GUI | Não permitida |
| Sistema de build | CMake + Ninja |
| Compiladores iniciais | GCC/MinGW-w64 e MSVC |
| Configurações de build | Debug e Release |
| Testes | Verificação independente da GUI; framework em aberto |
| Experimentos com `float` | Posteriores |
| SIMD e multithreading | Após perfilamento |
| Política de arquitetura | Implementação concreta antes de abstrações gerais |
