#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deque.h"

#define LARGURA 1000
#define ALTURA 500
#define MAX_NOS 8
#define NO_W 70
#define NO_H 50
#define ESPACO 110 /*Distancia entre o inicio de um no e o prox*/
#define MARGEM 60
#define LINHA_Y 260 /*Altura onde os Nos ficam*/
#define TOPO_Y 80 

typedef enum{
    PARADO,
    INS_INICIO,
    INS_FIM,
    REM_INICIO,
    REM_FIM
}Acao;

typedef struct{
    Acao acao;
    int valor;
    int indice;
    float y;
}Animacao;

static float slot_x(int i){
    return MARGEM + i * ESPACO;
}

/*Desenho*/

static void desenhar_no(SDL_Renderer *ren, float x, float y, int valor,
                        int r, int g, int b) {
    SDL_FRect caixa = { x, y, NO_W, NO_H };
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &caixa);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderRect(ren, &caixa);

    char txt[16];
    snprintf(txt, sizeof(txt), "%d", valor);
    SDL_RenderDebugText(ren, x + NO_W / 2 - 8, y + NO_H / 2 - 4, txt);
}

/* linha horizontal com ponta de seta em x2 */
static void seta_h(SDL_Renderer *ren, float x1, float x2, float y) {
    float dir = (x2 > x1) ? 1.0f : -1.0f;
    SDL_RenderLine(ren, x1, y, x2, y);
    SDL_RenderLine(ren, x2, y, x2 - dir * 8, y - 5);
    SDL_RenderLine(ren, x2, y, x2 - dir * 8, y + 5);
}

/* desloc = 1 empurra tudo uma posicao para a direita (abre espaco no inicio)
   ignorar = indice do no que esta sendo removido (ele e desenhado a parte) */
static void desenhar_deque(SDL_Renderer *ren, const Deque *d,
                           int desloc, int ignorar) {
    int n = d->tamanho;
    if (n == 0) return;

    /* nos */
    const No *p = d->inicio;
    for (int i = 0; i < n; i++) {
        if (i != ignorar)
            desenhar_no(ren, slot_x(i + desloc), LINHA_Y, p->valor, 40, 90, 200);
        p = p->prox;
    }

    /* setas prox (em cima) e prev (embaixo) entre nos vizinhos */
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    for (int i = 0; i < n - 1; i++) {
        float xa = slot_x(i + desloc) + NO_W;
        float xb = slot_x(i + 1 + desloc);
        seta_h(ren, xa, xb, LINHA_Y + 15);   /* prox */
        seta_h(ren, xb, xa, LINHA_Y + 35);   /* prev */
    }

    /* ligacao circular: do ultimo de volta para o primeiro */
    if (n >= 2) {
        float xi = slot_x(desloc) + NO_W / 2;
        float xf = slot_x(n - 1 + desloc) + NO_W / 2;
        float yb = LINHA_Y + NO_H;
        float yv = yb + 45;
        SDL_SetRenderDrawColor(ren, 255, 200, 60, 255);
        SDL_RenderLine(ren, xf, yb, xf, yv);
        SDL_RenderLine(ren, xf, yv, xi, yv);
        SDL_RenderLine(ren, xi, yv, xi, yb);
        SDL_RenderLine(ren, xi, yb, xi - 5, yb + 8);
        SDL_RenderLine(ren, xi, yb, xi + 5, yb + 8);
    }

    /* rotulos */
    SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
    if (n == 1) {
        SDL_RenderDebugText(ren, slot_x(desloc), LINHA_Y - 18, "INICIO/FIM");
    } else {
        SDL_RenderDebugText(ren, slot_x(desloc), LINHA_Y - 18, "INICIO");
        SDL_RenderDebugText(ren, slot_x(n - 1 + desloc), LINHA_Y - 18, "FIM");
    }
}

static void desenhar(SDL_Renderer *ren, const Deque *d, const Animacao *a) {
    SDL_SetRenderDrawColor(ren, 20, 20, 30, 255);
    SDL_RenderClear(ren);

    int desloc  = (a->acao == INS_INICIO) ? 1 : 0;
    int ignorar = (a->acao == REM_INICIO || a->acao == REM_FIM) ? a->indice : -1;
    desenhar_deque(ren, d, desloc, ignorar);

    /* no que esta sendo animado */
    if (a->acao == INS_INICIO || a->acao == INS_FIM)
        desenhar_no(ren, slot_x(a->indice), a->y, a->valor, 60, 170, 90);   /* verde */
    else if (a->acao == REM_INICIO || a->acao == REM_FIM)
        desenhar_no(ren, slot_x(a->indice), a->y, a->valor, 200, 60, 60);   /* vermelho */

    SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
    SDL_RenderDebugText(ren, 20, 20, "I = inserir no inicio    F = inserir no fim");
    SDL_RenderDebugText(ren, 20, 36, "D = remover do inicio    R = remover do fim    ESC = sair");

    char info[64];
    snprintf(info, sizeof(info), "tamanho: %d / %d", d->tamanho, MAX_NOS);
    SDL_RenderDebugText(ren, 20, 460, info);

    SDL_RenderPresent(ren);
}

/* ---------- ANIMACAO ---------- */

static void iniciar_acao(Animacao *a, const Deque *d, Acao acao) {
    if (a->acao != PARADO) return;   /* ja tem animacao em andamento */
    if ((acao == INS_INICIO || acao == INS_FIM) && d->tamanho >= MAX_NOS) return;
    if ((acao == REM_INICIO || acao == REM_FIM) && d->tamanho == 0) return;

    a->acao  = acao;
    a->valor = rand() % 90 + 10;     /* valores de 10 a 99 */

    switch (acao) {
        case INS_INICIO: a->indice = 0;            a->y = TOPO_Y; break;
        case INS_FIM:    a->indice = d->tamanho;   a->y = TOPO_Y; break;
        case REM_INICIO:
            a->indice = 0;
            a->y = LINHA_Y;
            a->valor = d->inicio->valor;
            break;
        case REM_FIM:
            a->indice = d->tamanho - 1;
            a->y = LINHA_Y;
            a->valor = d->inicio->prev->valor;
            break;
        default: break;
    }
}

/* chamada uma vez por quadro: avanca a animacao e, quando termina,
   aplica a operacao de verdade na estrutura (mexendo nos ponteiros) */
static void atualizar(Animacao *a, Deque *d) {
    switch (a->acao) {
        case INS_INICIO:
        case INS_FIM:
            a->y += 4;
            if (a->y >= LINHA_Y) {
                if (a->acao == INS_INICIO) deque_inserir_inicio(d, a->valor);
                else                       deque_inserir_fim(d, a->valor);
                a->acao = PARADO;
            }
            break;
        case REM_INICIO:
        case REM_FIM:
            a->y -= 4;
            if (a->y <= TOPO_Y) {
                if (a->acao == REM_INICIO) deque_remover_inicio(d, NULL);
                else                       deque_remover_fim(d, NULL);
                a->acao = PARADO;
            }
            break;
        default: break;
    }
}

/* ---------- MAIN ---------- */

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Erro ao iniciar SDL: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *win;
    SDL_Renderer *ren;
    if (!SDL_CreateWindowAndRenderer("Deque Circular", LARGURA, ALTURA, 0, &win, &ren)) {
        SDL_Log("Erro ao criar janela: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    srand((unsigned)time(NULL));

    Deque d;
    deque_iniciar(&d);
    Animacao anim = { PARADO, 0, 0, 0 };

    int rodando = 1;
    while (rodando) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) rodando = 0;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                switch (e.key.key) {
                    case SDLK_I:      iniciar_acao(&anim, &d, INS_INICIO); break;
                    case SDLK_F:      iniciar_acao(&anim, &d, INS_FIM);    break;
                    case SDLK_D:      iniciar_acao(&anim, &d, REM_INICIO); break;
                    case SDLK_R:      iniciar_acao(&anim, &d, REM_FIM);    break;
                    case SDLK_ESCAPE: rodando = 0;                         break;
                    default: break;
                }
            }
        }

        atualizar(&anim, &d);
        desenhar(ren, &d, &anim);
        SDL_Delay(16);   /* ~60 quadros por segundo */
    }

    deque_liberar(&d);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}