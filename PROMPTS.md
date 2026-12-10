# Prompts utilizados no desenvolvimento

Prompts utilizados durante o desenvolvimento do **Masmorra Stealth 3D**, em
ordem cronológica. Cada prompt é seguido do resultado correspondente na
implementação.

## Estrutura do jogo e câmera

**1.** Defina a dinâmica do jogo de forma simples e coerente com os requisitos
do trabalho. A câmera deve ficar posicionada logo atrás do personagem enquanto
ele avança pela masmorra.

> Resultado: câmera em terceira pessoa atrás do personagem e estrutura geral do jogo.

**2.** Evite sombras projetadas em tempo real. Construa o clima da masmorra com
iluminação baixa, luzes pontuais das tochas e névoa.

> Resultado: ambiente escuro, com névoa e atenuação da luz das tochas com a distância.

**3.** Substitua o modelo provisório por um personagem de ladrão, organize a
masmorra em corredores e acrescente um mapa para o jogador se orientar no
labirinto.

> Resultado: ladrão como personagem, labirinto com corredores e base do minimapa.

**4.** Obtenha e converta modelos 3D gratuitos compatíveis com o estilo da
masmorra para o personagem, os inimigos e o objeto final.

> Resultado: modelos KayKit (ladrão, esqueletos e cajado) convertidos para `.obj`.

**5.** Mantenha a câmera atrás e levemente acima do personagem enquanto ele
percorre o labirinto, e espalhe tesouros pelo caminho.

> Resultado: tesouros coletáveis pelo labirinto.

## Mecânicas de furtividade

**6.** Permita visualizar o rosto do personagem olhando para trás. Crie uma
mecânica para evitar o campo de visão dos esqueletos e inclua inimigos que
bloqueiem corredores, com base em jogos de masmorra conhecidos. 

> Resultado: tecla Q (olhar para trás), cone de visão, alerta e guardas bloqueando passagens.

**7.** Adicione zoom ao mapa pela roda do mouse para localizar os inimigos. Crie
uma sala final do tesouro, acessível com uma chave, onde um objeto encerra o
jogo e devolve o personagem ao mundo real.

> Resultado: zoom no mapa, sala do tesouro com o cajado, chave e portão.

**8.** Incline a câmera levemente para cima e aumente a distância em relação ao
personagem.

> Resultado: ajuste da altura e da distância da câmera em terceira pessoa.

**9.** Use uma única janela de jogo, com um mapa em que seja possível ver os
esqueletos.

> Resultado: minimapa mostrando os esqueletos.

## Labirinto e sala do tesouro

**10.** Permita arrastar o mapa, amplie o labirinto e coloque no centro uma sala
trancada, com estética própria, acessível apenas com a chave.

> Resultado: mapa arrastável e sala central trancada, com visual próprio.

**11.** Reduza o tamanho do labirinto e corrija as rotas dos esqueletos para que
não atravessem as paredes.

> Resultado: labirinto menor e rotas em curvas de Bézier contidas nos corredores.

**12.** Substitua o esqueleto que gira continuamente por um guarda com
comportamento mais claro e redesenhe os obstáculos ao redor dele.

> Resultado: guarda que alterna o olhar entre duas direções, com pausas, e caixotes de cobertura.

**13.** Faça os esqueletos capturarem o jogador e adicione um comando para se
esconder atrás de baús e caixotes.

> Resultado: captura ao ser visto e tecla Espaço para se esconder.

## Objetivo e final

**14.** Permita coletar a chave, abrir o portão de acesso ao cajado e encerrar o
jogo ao pegá-lo, com um pequeno salto do personagem e um clarão do cajado. Os
avisos na tela devem estar em inglês.

> Resultado: coleta da chave, portão animado, final com salto e clarão, textos em inglês.

**15.** Reduza o objetivo para uma única chave.

> Resultado: uma chave abre a sala do tesouro.

**16.** Reduza o labirinto e faça a chave voltar ao lugar original quando o
jogador for capturado.

> Resultado: labirinto final de 19 × 15 células; a chave é devolvida na captura.

**17.** Posicione a entrada da sala central no lado direito.

> Resultado: portão da sala central no lado direito.

**18.** Mantenha os esqueletos e os campos de visão, e crie uma segunda entrada
para a sala central a partir da área onde fica a chave.

> Resultado: segunda entrada para a sala central, perto da salinha da chave.

## Requisitos e funcionalidade extra

**19.** Ajuste a implementação para atender aos requisitos de Computação Gráfica
do enunciado: dois tipos de câmera distintos, um objeto com movimento curvo por
Bézier cúbica e todos os testes de intersecção em `collisions.cpp`.

> Resultado: câmera livre (tecla F), espectro em laço de Bézier curvo e testes de intersecção reunidos em `collisions.cpp`.

**20.** Implemente a funcionalidade extra descrita no SPEC (minimapa, indicador
de visibilidade, partículas e transparência), o baú com a lanterna e o README
completo.

> Resultado: minimapa, olho de visibilidade, partículas de poeira, baú com lanterna e README.

**21.** Adicione uma fonte luminosa ao jogo. Essa fonte deve usar o sistema de coordenadas do jogador como referência. A fonte vai ser uma esfera brilhante que o jogador vai levar em sua cintura e serve para iluminar a área ao redor em um raio pequeno. A esfera deve ser visível e de coloração verde.

> Resultado: o personagem carrega uma esfera luminosa verde em sua cintura.

**22.** Posicione, na ponta de cada tocha, uma pequena chama no formato de um
cone com cor própria e brilho emissivo no shader. Adicione junto à isso um
efeito de oscilação leve de brilho e tamanho na chama.

> Resultado: chamas cônicas laranja e amarelas nas tochas, com emissão própria e leve oscilação de brilho e tamanho.

**23.** Faça as tochas serem as principais fontes de iluminação, concentrando
a luz em pequenas áreas ao redor delas.

> Resultado: iluminação ambiente mais baixa e alcance limitado das tochas e fontes secundárias para criar áreas localizadas de luz.

**24.** Deixe a cor do raio de visão dos esqueletos menos saturada e com
aparência de luz saindo dos olhos.

> Resultado: cone de visão em tons quentes mais suaves, transparência reduzida e desvanecimento gradual com a distância.

**25.** Corrija o minimapa caso a mudança visual no cone dos esqueletos tenha
afetado seu desenho.

> Resultado: desenho sólido do minimapa separado do shader de desvanecimento do cone de visão.

**26.** Faça com que, ao apertar a tecla ESC, o jogo inteiro pause e abra um pequeno meu de pause, o jogo é para ainda ser visível mas estár com um efeito de blur enquanto duas opções aparece "Voltar" e "Sair", ao apertar "Sair" o jogo fecha, ao apertar "Voltar" ou clicar ESC outra vez o jogo despausa.

> Resultado: tela de pause implementada com os botões “Voltar ao jogo” e “Sair do jogo”.
