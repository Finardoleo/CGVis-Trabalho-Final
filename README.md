# Masmorra Stealth 3D

Trabalho final de **Computação Gráfica e Visualização I (INF01047) — INF/UFRGS**.

**Integrantes:** Fábio (`fccieslak`) e Leonardo Greco Fin (`Finardoleo`).

[Vídeo final de demonstração (YouTube, não listado)](https://youtu.be/ILMi2JyIj9k)

![Ladrão no corredor, com o minimapa e o olho de visibilidade no canto](images/readme/corredor.jpg)

## O jogo

O jogador controla um **ladrão** dentro de uma masmorra escura em forma de
labirinto. O objetivo é encontrar a **chave**, abrir um dos **portões da sala
do tesouro**, no centro do labirinto, e pegar o **cajado mágico**. Ao pegar o
cajado, o ladrão dá um pulo, o cajado solta um clarão e o jogo termina com a
tela "YOU ESCAPED!", que mostra os tesouros coletados e o tempo.

Pelo caminho, **esqueletos** patrulham os corredores e **guardas** vigiam as
salinhas. Cada esqueleto tem um **cone de visão**, desenhado no chão. Se o
ladrão fica dentro do cone, sem nada no meio, o esqueleto o nota ("?"), o
alerta sobe até "!" e o ladrão é **capturado**: a tela fica vermelha, ele
volta ao início e perde a chave, se ainda não tiver aberto um portão. Para
não ser visto, o jogador pode **agachar**, **esconder-se** atrás de baús,
caixotes e barris, ou usar a **lanterna mágica** encontrada num baú, que
derruba os esqueletos por alguns segundos. Na sala do tesouro flutua um
**espectro** semitransparente, que também é quem ressuscita os esqueletos
derrubados.

| Visão dos esqueletos | Sala do tesouro com o espectro |
|---|---|
| ![Guarda vendo o ladrão: cone vermelho e olho aberto](images/readme/visao_esqueleto.jpg) | ![Sala do tesouro com o cajado e o espectro](images/readme/sala_tesouro.jpg) |

| Câmera de mapa (M) | Final |
|---|---|
| ![Câmera de mapa vista de cima](images/readme/camera_mapa.jpg) | ![Tela final](images/readme/final.jpg) |

## Controles

| Tecla / mouse | Ação |
|---|---|
| **W A S D** | Andar (frente/trás na direção do ladrão, lados); segure **Shift** para correr |
| **Setas ← →** ou **botão esquerdo + arrastar** | Virar o ladrão |
| **Botão direito + arrastar** | Girar a câmera em volta do ladrão |
| **Roda do mouse** | Distância da câmera (na câmera de mapa: zoom) |
| **Ctrl** (segurar) | Agachar (mais lento, visto só de mais perto) |
| **Espaço** | Esconder-se perto de baú, caixote ou barril (andar sai do esconderijo) |
| **E** | Abrir o baú / pegar o cajado |
| **L** | Usar a lanterna (3 usos; atinge esqueletos a até 15 unidades, mesmo fora do cone de visão deles; paredes bloqueiam) |
| **Q** (segurar) | Olhar para trás (a câmera vai para a frente do ladrão) |
| **M** | Câmera de mapa (vista de cima; arrastar move, roda dá zoom) |
| **F** | Câmera livre (WASD voa, arrastar/setas olham, Espaço/Shift sobem/descem) |
| **H** | Mostrar/ocultar a ajuda |
| **ENTER** | Jogar de novo (na tela final) |
| **ESC** | Pausar/retomar; no menu, escolha “Sair do jogo” para fechar |

## Compilação e execução

O projeto usa o mesmo sistema de compilação do código-base da disciplina.
Os passos completos para cada sistema estão em [`COMPILACAO.md`](COMPILACAO.md).

**Linux (Ubuntu):**

```bash
sudo apt-get install build-essential cmake libx11-dev libxrandr-dev \
                     libxinerama-dev libxcursor-dev libxcb1-dev libxext-dev \
                     libxrender-dev libxfixes-dev libxau-dev libxdmcp-dev libgl1-mesa-dev
git clone https://github.com/Finardoleo/CGVis-Trabalho-Final.git
cd CGVis-Trabalho-Final
make
make run
```

**macOS:** instalar as ferramentas de linha de comando da Apple (que incluem
o compilador e o `make`), o [Homebrew](https://brew.sh) e a biblioteca GLFW;
depois, compilar e executar com o `Makefile.macOS`:

```bash
xcode-select --install
brew install glfw
git clone https://github.com/Finardoleo/CGVis-Trabalho-Final.git
cd CGVis-Trabalho-Final
make -f Makefile.macOS
make -f Makefile.macOS run
```

**VS Code (Linux ou Windows):** abrir a pasta do projeto, instalar as extensões
sugeridas (C/C++ e CMake Tools), escolher o compilador quando solicitado e
clicar no botão ▶ da barra inferior. No Windows, é preciso ter o MinGW-w64
(GCC) e o CMake instalados, e o caminho da pasta não pode ter espaços.

O executável é gerado em `bin/` e deve ser executado a partir dessa pasta,
porque os modelos, as texturas e os shaders são lidos por caminhos relativos
(`../../data/...` e `../../src/...`). Os comandos `make run`,
`make -f Makefile.macOS run` e o botão ▶ do VS Code já fazem isso.

NENHUM ARQUIVO EXTRA É NECESSÁRIO.

## Requisitos e onde estão no código

| Requisito | Implementação |
|---|---|
| **Matrizes Model, View e Projection** | Somente as funções de `include/matrices.h` vistas em aula (`Matrix_Translate`, `Matrix_Rotate_*`, `Matrix_Scale`, `Matrix_Camera_View`, `Matrix_Perspective`, `Matrix_Orthographic`). Nenhuma função pronta de câmera ou transformação (como `glm::lookAt` ou `glm::perspective`) é usada. |
| **Malhas poligonais complexas** | Modelos `.obj` da masmorra, do ladrão, de dois tipos de esqueleto, do cajado e da decoração (`data/`), carregados por `ObjModel` e `BuildTrianglesAndAddToVirtualScene()`. |
| **Transformações controladas pelo usuário** | `UpdatePlayer()`: o teclado e o mouse mudam a posição e a direção do ladrão (agachar muda a escala). Ele é desenhado com `Matrix_Translate * Matrix_Rotate_Y * Matrix_Scale`. |
| **Câmeras** | No laço principal de `main()`: **3ª pessoa** (look-at no ladrão, posição atrás dele calculada com seno/cosseno do ângulo, suavizada por Δt e impedida de atravessar paredes), **mapa** (look-at de cima, com zoom e arrastar) e **câmera livre** (posição e direção próprias, por ângulos yaw/pitch; `UpdateFreeCamera()`). |
| **Instâncias** | `struct Instance` e `BuildDungeon()`: o labirinto (`DUNGEON_MAP`, um "desenho" em texto) gera centenas de instâncias das mesmas malhas (pisos, paredes, tochas, caixotes, moedas), cada uma com sua própria matriz Model. |
| **Testes de intersecção** (`src/collisions.cpp`) | `AABB_Intersects` (jogador × paredes, baús, caixotes e portões fechados, em `PlayerCollides()`), `Ray_AABB` (linha de visão dos esqueletos, câmera que não atravessa paredes, alcance da lanterna), `CirclesIntersectXZ` (jogador × esqueleto e coleta de itens), `PointAABBDistanceXZ` (esconderijos e baú) e `AABB_Transform` (caixa de cada objeto no mundo). |
| **Iluminação** | `src/shader_fragment.glsl`: modelo de Phong (ambiente + difuso + especular), avaliado por fragmento, com até 8 luzes pontuais (as tochas mais próximas, que tremulam com o tempo, a luz verde do cajado e o clarão da lanterna). A intensidade decai com a distância: `1 / (1 + 0.35 d + 0.22 d²)`. O piso é brilhante (glossy), com Ks e expoente q do termo especular maiores (`Instance::specular`, `Instance::shininess`). Há também névoa exponencial. |
| **Texturas** | Quatro imagens (`dungeon_texture.png`, `rogue_texture.png`, `skeleton_texture.png`, `mage_texture.png`), mapeadas pelas coordenadas de textura dos próprios `.obj` (`TextureImage2` a `TextureImage5` no shader). |
| **Curvas de Bézier cúbicas** | `include/bezier.h`: `CubicBezier::Point` (B(t)) e `CubicBezier::Tangent` (B'(t)). `BuildBezierPath()` monta um caminho suave por pontos de passagem (pontos de controle internos pela construção de Catmull-Rom). O **espectro** percorre um laço fechado e curvo em volta do cajado, ondulando em planta e em altura (`BuildSpectre()`, `UpdateSpectre()`). Os **patrulheiros** fazem suas rondas da mesma forma (`UpdateSkeletons()`). O parâmetro avança `velocidade·Δt / |B'(t)|`, para a velocidade ser constante ao longo da curva. |
| **Animação baseada no tempo** | Todo movimento usa Δt: jogador, câmeras (inclusive a suavização, com `1 - e^(-kΔt)`), esqueletos, espectro, portões, chave, partículas, tochas e efeitos de tela. |
| **Interação em tempo real, mouse e teclado** | Callbacks `KeyCallback`, `MouseButtonCallback`, `CursorPosCallback` e `ScrollCallback`. |

### Lógica do jogo

- **Visão dos esqueletos** (`UpdateVision()`): o jogador é visto se está a
  menos do alcance (10 unidades; 6 agachado), dentro do ângulo do cone (35° para
  cada lado, testado pelo produto escalar entre a direção do olhar e a direção
  até o jogador) e sem nenhuma caixa de colisão no caminho do raio que vai do
  olho do esqueleto até a cabeça do jogador. O alerta sobe mais rápido quanto
  mais perto o esqueleto estiver; encostar num esqueleto é captura imediata.
- **Cone de visão** (`DrawVisionCone()`): um leque de triângulos no chão,
  recalculado a cada quadro. Cada raio do leque é cortado onde bate numa parede
  ou objeto, por isso o cone mostra as "sombras" seguras atrás dos caixotes.
- **Esqueletos:** patrulheiros (capuz) seguem rondas em Bézier; guardas
  (capacete) ficam parados alternando o olhar entre duas direções, com pausas.
  Ao ver o jogador, o esqueleto para e se vira para ele.
- **Objetivo** (`UpdateObjectives()`): coleta da chave e dos tesouros, abertura
  animada dos portões e sequência final ao pegar o cajado.

## Funcionalidade extra

Conforme descrito no `SPEC.md`:

- **HUD com minimapa** (`DrawMinimapAndEye()`): no canto superior direito, a
  masmorra é desenhada de novo de forma simplificada (quadrados coloridos) numa
  região menor da tela (`glViewport`). A câmera do minimapa é uma câmera de mapa
  centrada no jogador (`Matrix_Camera_View` olhando para baixo) com **projeção
  ortográfica** (`Matrix_Orthographic`). Ele mostra paredes, sala do tesouro,
  portões, chave, tesouros, baú, cajado, o espectro, os esqueletos com seus
  cones e o ladrão (um triângulo apontando para onde ele olha).
- **Indicador de visibilidade (olho):** ao lado do minimapa, um olho desenhado
  com triângulos em coordenadas normalizadas. As pálpebras são parábolas
  `y = ±abertura·(1 − x²)`. Ele abre e fica vermelho quando algum esqueleto vê o
  ladrão, fica entreaberto quando ninguém vê e fecha quando o ladrão está
  escondido. A abertura muda suavemente com o tempo.
- **Partículas de poeira** (`UpdateParticles()`): soltas pelos pés do ladrão
  enquanto ele anda. Cada partícula tem posição, velocidade, gravidade e tempo
  de vida, e é desenhada como um **billboard**: um quadrado montado com os
  vetores "direita" e "cima" da câmera (lidos da matriz View), que fica sempre
  de frente para a câmera e vai ficando transparente até sumir.
- **Espectro com transparência (alpha blending):** desenhado depois dos objetos
  opacos, com `glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)`, alpha 0.45 e
  sem escrever no Z-buffer. Quando a lanterna derruba um esqueleto, o espectro
  aparece girando e descendo sobre ele nos últimos 2 segundos e o ressuscita.
  Os cones de visão usam a mesma técnica de transparência.

## Relação com o SPEC

O jogo segue a especificação do `SPEC.md`: ladrão em terceira pessoa, esqueletos
com patrulha em Bézier e cone de visão com raycast, agachar e se esconder,
baús com itens luminosos que derrubam esqueletos, espectro que os ressuscita,
tochas como luzes pontuais, cajado com luz intensa, duas câmeras (3ª pessoa e
vista de cima) e o HUD com minimapa e olho. Na implementação:

- o objetivo foi concretizado como **uma chave**, que abre a sala do tesouro;
  os **tesouros** ficam espalhados pelo labirinto e são contabilizados no HUD;
- a "saída" é o próprio **cajado mágico**: pegá-lo encerra o jogo;
- além do pedido, há uma **câmera livre** (tecla F), o **chão brilhante**
  (glossy) e a **névoa**.

## Contribuições de cada integrante

Leonardo:
  - Preview dos modelos, iluminação, câmera, movimentação, colissão, esqueletos e suas curvas de Bézier, mecânica da visão dos esqueletos, efeito gloosy, layout do mapa, documentação, pequenas mudanças ou ajustes de controles e iluinação, esfera verda na cintura do personagem, tochas.

Fábio:
  - Spec, câmera, movimentação, colissão, esqueletos e suas curvas de Bézier, mecânica da visão dos esqueletos, elementos do mapa e final do jogo, compilação macOS, minimapa, poeira, baú e lanterna.

## Uso de ferramentas de IA

**Ferramentas usadas:** Claude (Anthropic) e GitHub Copilot.

A IA foi usada de maneira geral ao longo do trabalho, seja para fazer pequenos ajustes, gerar ou revisar código, ou até mesmo para fornecer sugestões quanto ao desenvolvimento do trabalho, quando necessário. Nesse aspecto, o Claude foi usado principalmente na tomada de decisões técnicas, enquanto o GitHub CoPilot foi utilizado principalmente para gerar código.

A IA potencializou o nosso rendimento tanto positiva quanto negativamente. Isto é, quando nós mesmos não tínhamos muita noção de como fazer algo, naturalmente explicávamos de uma forma menos técnica e mais abstrata, o que causava resultados imprevisíveis. Assim, muito tempo foi perdido ao tentar explicar para a IA algo visual como se ela fosse uma pessoa. Entretanto, nos casos em que sabíamos o que queríamos, era extremamente fácil utilizar a IA. Um exemplo foi a esfera verde na cintura do personagem: talvez, se o prompt fosse "adiciona uma bola verde que brilha na cintura do personagem", o resultado não fosse bom, mas, ao explicar como queríamos adicionar uma esfera em relação ao sistema de coordenadas do jogador e como posicioná-la, conseguimos quase de imediato o resultado desejado. Portanto, a IA era uma representação do nosso conhecimento: se sabíamos o que queríamos e qual era a teoria, utilizar a IA tornava o processo indolor e rápido. Entretanto, ao tentar usá-la sem conhecimentos técnicos, perdíamos muito tempo até conseguir um bom resultado. 

O uso de IA foi documentado no histórico de commits na forma "IA: [mensagem de commit]".

Os prompts principais podem ser encontrados em `prompt.md` no repositório.

## Estrutura do código

| Arquivo | Conteúdo |
|---|---|
| `src/main.cpp` | Laço principal, câmeras, mapa (`DUNGEON_MAP`, `BuildDungeon()`), jogador, esqueletos, espectro, visão, objetivos, minimapa, olho, partículas e callbacks |
| `src/collisions.cpp`, `include/collisions.h` | Testes de intersecção |
| `include/bezier.h` | Curvas de Bézier cúbicas |
| `include/matrices.h` | Matrizes de transformação, câmera e projeção (código-base da disciplina) |
| `src/shader_vertex.glsl`, `src/shader_fragment.glsl` | Shaders: transformação dos vértices, iluminação, texturas, névoa e transparência |
| `data/` | Modelos `.obj` e texturas. As origens estão em [`data/FONTES.txt`](data/FONTES.txt) |

A cena original do laboratório (esfera, coelho e plano) continua disponível
executando o programa com o argumento `--lab`.

## Créditos dos modelos

Todos os modelos 3D e texturas da masmorra e dos personagens são de
**Kay Lousberg** (pacotes KayKit, licença **CC0**):
[Dungeon Remastered](https://github.com/KayKit-Game-Assets/KayKit-Dungeon-Remastered-1.0),
[Character Pack: Adventurers](https://github.com/KayKit-Game-Assets/KayKit-Character-Pack-Adventures-1.0) e
[Character Pack: Skeletons](https://github.com/KayKit-Game-Assets/KayKit-Character-Pack-Skeletons-1.0).
Os personagens, originalmente em glTF, foram convertidos para `.obj` numa pose
fixa. Os detalhes estão em `data/FONTES.txt`.

