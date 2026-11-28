#ifndef SPRITES_H
#define SPRITES_H

#include <stdbool.h>
#include "cenarios.h"   /* reaproveita CENARIO_PAPEL, CENARIO_PLASTICO, CENARIO_VIDRO, CENARIO_METAL */

/* Retorna false se algum sprite nao puder ser carregado. */
bool spritesCarregar(void);

/* x, y = centro do personagem. Se piscando for true, nao desenha (efeito de dano). */
void desenharEco(float x, float y, bool olhandoEsquerda, bool piscando);
void ecoDefinirCarregando(bool carregando);

/* x, y = canto superior esquerdo (igual ao retangulo antigo). */
void desenharInimigo(float x, float y);

/* tipo: CENARIO_PAPEL / PLASTICO / VIDRO / METAL. x, y = canto superior esquerdo. */
void desenharLixo(int tipo, float x, float y);

void spritesLiberar(void);

#endif