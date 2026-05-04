#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

typedef struct Minheap {
  struct Esagono* nodi[10000];
  int dimensione;
} Minheap;

typedef struct Rotta {
  struct Esagono* destinazione;
  int costo_rotta;
} Rotta;

typedef struct Esagono{
  int costo;
  struct Esagono* vicini[6];
  struct Rotta* rotte_aeree[5];
  int num_rotte;
  int indice;
  int distanza;
  int visitato;
  int x;
  int y;
} Esagono;

typedef struct Nodo {
  Esagono* elemento;
  struct Nodo* next;
} Nodo;

typedef struct Queue {
  Nodo* rear;
  Nodo* front;
} Queue;

Esagono** init (int num_colonne, int num_righe) {
  Esagono** mappa;

  mappa = malloc(num_colonne * sizeof(Esagono*));

  for (int i=0; i < num_colonne; i++)
    mappa[i] = malloc(num_righe * sizeof(Esagono));

  int cont = 1;

  for (int i=0; i<num_righe; i++) {
    for (int j=0; j<num_colonne; j++) {
        mappa[j][i].costo = cont;
        mappa[j][i].x=j;
        mappa[j][i].y=i;
        mappa[j][i].num_rotte = 0;
        mappa[j][i].indice = -1;
        mappa[j][i].distanza = INT_MAX;
        mappa[j][i].visitato = 0;
    }
  }

  for (int i=num_righe-1; i>=0; i--) {
    for (int j=0; j<num_colonne; j++) {
      for (int z=1; z<=6; z++){
        if (z == 1) {
          if (i == num_righe-1 || (i % 2 == 0 && j == 0))
            mappa[j][i].vicini[0] = NULL;
          else if (i % 2 == 0)
            mappa[j][i].vicini[0] = &mappa[j-1][i+1];
          else
            mappa[j][i].vicini[0] = &mappa[j][i+1];
        }
        else if (z == 2) {
          if (i == num_righe-1 || (i % 2 == 1 && j == num_colonne - 1))
            mappa[j][i].vicini[1] = NULL;
          else if (i % 2 == 0)
            mappa[j][i].vicini[1] = &mappa[j][i+1];
          else
            mappa[j][i].vicini[1] = &mappa[j+1][i+1];
        }
        else if (z == 3) {
          if (j == num_colonne - 1)
            mappa[j][i].vicini[2] = NULL;
          else
            mappa[j][i].vicini[2] = &mappa[j+1][i];
        }
        else if (z == 4) {
          if (i == 0 || (i % 2 == 1 && j == num_colonne -1))
            mappa[j][i].vicini[3] = NULL;
          else if (i % 2 == 0)
            mappa[j][i].vicini[3] = &mappa[j][i-1];
          else
            mappa[j][i].vicini[3] = &mappa[j+1][i-1];
        }
        else if (z == 5) {
          if (i == 0 || (i % 2 == 0 && j == 0))
            mappa[j][i].vicini[4] = NULL;
          else if (i % 2 == 0)
            mappa[j][i].vicini[4] = &mappa[j-1][i-1];
          else
            mappa[j][i].vicini[4] = &mappa[j][i-1];
        }
        else if (z == 6) {
          if (j == 0)
            mappa[j][i].vicini[5] = NULL;
          else
            mappa[j][i].vicini[5] = &mappa[j-1][i];
        }
      }
    }
  }

    return mappa;
  }

void stampa_mappa (int num_colonne, int num_righe, Esagono** mappa) {
  int cont;
  if (num_righe % 2 == 1)
    cont = 0;
  else
    cont = 1;

  for (int i=num_righe-1; i>=0; i--) {
    for (int j=0; j<num_colonne; j++) {
        if (cont % 2 == 0)
          printf("%d ", mappa[j][i].costo);
        else
          printf(" %d", mappa[j][i].costo);
    }
    cont++;
    printf("\n");
  }
}

int max_3(int a, int b, int c) {
  if ((a >= b && b >= c) || (a >= c && c >= b))
    return a;
  else if ((b >= a && a >= c) || (b > c && c >= a))
    return b;
  else
    return c;
}

void init_queue(Queue* q) {
  q -> front = NULL;
  q -> rear = NULL;
}

void enqueue(Queue* q, Esagono* item) {
  Nodo* nuovo = malloc(sizeof(Nodo));
  nuovo -> elemento = item;
  nuovo -> next = NULL;

  if (q->front == NULL) {
    q -> front = nuovo;
    q -> rear = nuovo;
  }
  else {
    q -> rear -> next = nuovo;
    q -> rear = q -> rear -> next;
  }
}

Esagono* dequeue(Queue* q) {
  Esagono* item;
  Nodo* temp;

  if (q -> front == NULL)
    return NULL;

  if (q -> front -> next == NULL)
    q -> rear = NULL;

  temp = q -> front;
  q -> front = temp -> next;
    
  item = temp -> elemento;

  free(temp);

  return item;
}
int Dist_esagoni(int Xcol, int Xrow, int Ycol, int Yrow) {

  int Cub_x1, Cub_y1, Cub_z1;
  int Cub_x2, Cub_y2, Cub_z2;
 
  Cub_x1 = Xcol - (Xrow - (Xrow % 2)) / 2 ;
  Cub_z1 = Xrow;
  Cub_y1 = -Cub_x1 - Cub_z1;

  Cub_x2 = Ycol - (Yrow - (Yrow % 2)) / 2;
  Cub_z2 = Yrow;
  Cub_y2 = -Cub_x2 - Cub_z2;

  return max_3(abs(Cub_x1 - Cub_x2), abs(Cub_y1 - Cub_y2), abs(Cub_z1 - Cub_z2));
}

float max_2(float b) {
  if (b > 0)
    return b;
  else
    return 0;
}

void change_cost(int x, int y, int v, int raggio, Esagono** mappa) {
  Queue* q = malloc(sizeof(Queue));
  Esagono* item;
  init_queue(q);
  enqueue(q, &mappa[x][y]);

  while (q -> front != NULL) {
    item = dequeue(q);
    if (item -> visitato == 0) {
      item -> costo = item -> costo + (v * max_2((raggio - Dist_esagoni(x, y, item -> x, item -> y))/(float)raggio));
      if (item -> costo <= 0)
        item -> costo = 0;
      else
        if (item -> costo > 100)
          item -> costo = 100;
      item -> visitato = 1;
      for (int i=0; i<6; i++) {
        if (item -> vicini[i] != NULL && item -> vicini[i] -> visitato == 0 &&  
          Dist_esagoni(x, y, item -> vicini[i] -> x, item -> vicini[i] -> y) < raggio)
          enqueue(q, item -> vicini[i]);
      }
    }
  }
}

void toggle_air_route(int x1, int y1, int x2, int y2, Esagono** mappa) {
  int numero_rotte, somma_rotte = 0, totale_rotta, esistente=0;
  Rotta* nuova_rotta = malloc(sizeof(Rotta));
  numero_rotte = mappa[x1][y1].num_rotte;

  for (int i=0; i<numero_rotte; i++) {
    somma_rotte = somma_rotte + mappa[x1][y1].rotte_aeree[i] -> costo_rotta;
    if (mappa[x1][y1].rotte_aeree[i] -> destinazione -> x == x2 &&
      mappa[x1][y1].rotte_aeree[i] -> destinazione -> y == y2) {
        mappa[x1][y1].num_rotte --;
      if (numero_rotte == 1)
        esistente = 1;
      else 
        mappa[x1][y1].rotte_aeree[i] -> destinazione = mappa[x1][y1].rotte_aeree[numero_rotte - 1] -> destinazione;
    }
  }

  if (esistente == 0) {
    totale_rotta = (somma_rotte + mappa[x1][y1].costo) / (mappa[x1][y1].num_rotte + 1);
    mappa[x1][y1].rotte_aeree[mappa[x1][y1].num_rotte] = nuova_rotta;
    mappa[x1][y1].rotte_aeree[mappa[x1][y1].num_rotte] -> destinazione = &mappa[x2][y2];
    mappa[x1][y1].rotte_aeree[mappa[x1][y1].num_rotte] -> costo_rotta = totale_rotta;
    mappa[x1][y1].num_rotte++;
  }
}

void init_min_heap (Minheap* h) {
  h -> dimensione = 0;
}

void min_heapify_up(Minheap* h, int pos) {
  Esagono* temp;
  int padre = (pos - 1) / 2;
  
  if (h -> nodi[pos] -> distanza < h -> nodi[padre] -> distanza) {
    temp = h -> nodi[padre];
    h -> nodi[padre] = h -> nodi[pos];
    h -> nodi[pos] = temp;
    h -> nodi[padre] -> indice = padre;
    h -> nodi[pos] -> indice = pos;
    min_heapify_up(h, padre);
  }
}

void insert_min_heap(Minheap* h, Esagono* esagono, int costo) {
  int i = h -> dimensione;
  h -> nodi[i] = esagono;
  h -> nodi[i] -> distanza = costo;
  h -> nodi[i] -> indice = i;
  h -> dimensione ++;

  min_heapify_up(h, i);
}

void min_heapify_down (Minheap* h, int padre) {
  int left = 2 * padre + 1;
  int right = 2 * padre + 2;
  int min;
  Esagono* temp;

  if (left < h -> dimensione && h -> nodi[left] -> distanza < h -> nodi[padre] -> distanza)
    min = left;
  else
    min = padre;

  if (right < h -> dimensione && h -> nodi[right] -> distanza < h -> nodi[min] -> distanza)
    min = right;
  if (min != padre) {
    temp = h -> nodi[padre];
    h -> nodi[padre] = h -> nodi[min];
    h -> nodi[min] = temp;
    h -> nodi[padre] -> indice = padre;
    h -> nodi[min] -> indice = min;
    min_heapify_down(h, min);
  }

}

Esagono* heap_extract_min(Minheap* h) {
  if (h -> dimensione == 0)
    return NULL;

  if (h -> dimensione == 1) {
    h -> dimensione --;
    return h -> nodi[0];
  }
  Esagono* minimo = h -> nodi[0];
  int i = h -> dimensione - 1;
  h -> nodi[0] = h -> nodi[i];
  h -> nodi[0] -> indice = i;
  
  h -> dimensione --;

  min_heapify_down(h, 0);

  return minimo;
}

void decrease_key(Minheap* h, Esagono* dato, int nuovo_valore) {
  int pos = dato -> indice;

  if (nuovo_valore >= h -> nodi[pos] -> distanza)
    return;

  h -> nodi[pos] -> distanza = nuovo_valore;

  min_heapify_up(h, pos);
}

void init_esagoni (Esagono** mappa, int num_colonne, int num_righe) {
  for (int i=0; i<num_righe; i++) {
    for (int j=0; j<num_colonne; j++) {
        mappa[j][i].visitato = 0;
        mappa[j][i].distanza = INT_MAX;
        mappa[j][i].indice = -1;
    }
  }
}

int travel_cost (int xp, int yp, int xd, int yd, Esagono** mappa) {
  Esagono* sorgente = &mappa[xp][yp];

  if (sorgente -> x == xd && sorgente -> y == yd)
    return 0;

  Esagono* esagono;
  Minheap* h = malloc(sizeof(Minheap));
  int nuovo_costo;

  init_min_heap(h);
  insert_min_heap(h, sorgente, sorgente -> costo);

  do {
    esagono = heap_extract_min(h);

    if (esagono != NULL) {

      if (esagono -> x == xd && esagono -> y == yd) {
        free(h);
        return esagono -> distanza;
      }

      if (esagono -> visitato == 0) {
        esagono -> visitato = 1;
        if (esagono -> costo != 0) {
          for (int i = 0; i < 6; i++) {
            if (esagono -> vicini[i] != NULL && esagono -> vicini[i] -> visitato == 0) {
              if (esagono -> vicini[i] -> x == xd && esagono -> vicini[i] -> y == yd)
                nuovo_costo = esagono -> distanza;
              else
                nuovo_costo = esagono -> distanza + esagono -> vicini[i] -> costo;
              if (nuovo_costo < esagono -> vicini[i] -> distanza) {
                esagono -> vicini[i] -> distanza = nuovo_costo;
                if (esagono -> vicini[i] -> indice != -1)
                  decrease_key(h, esagono -> vicini[i], esagono -> vicini[i] -> indice);
                else
                  insert_min_heap(h, esagono -> vicini[i], nuovo_costo);
              }
            }
          }

          for (int i = 0; i < esagono -> num_rotte; i++) {
            if (esagono -> rotte_aeree[i] -> destinazione -> visitato == 0) {
              if (esagono -> rotte_aeree[i] -> destinazione -> x == xd && esagono -> rotte_aeree[i] -> destinazione -> y == yd)
                nuovo_costo = esagono -> distanza;
              else
                nuovo_costo = esagono -> distanza + esagono -> rotte_aeree[i] -> costo_rotta;
              if (nuovo_costo < esagono -> rotte_aeree[i] -> destinazione -> distanza) { 
                esagono -> rotte_aeree[i] -> destinazione -> distanza = nuovo_costo;
                if (esagono -> rotte_aeree[i] -> destinazione -> indice != -1)
                  decrease_key(h, esagono -> rotte_aeree[i] -> destinazione, esagono -> rotte_aeree[i] -> destinazione -> indice);
                else
                  insert_min_heap(h, esagono -> rotte_aeree[i] -> destinazione, nuovo_costo);
              } 
            }
          }
        }
      }
    }
  } while (esagono != NULL);

  free(h);
  return -1;
}

int main() {
    char istruzione[20];
    int num_colonne, num_righe;
    int x1, y1, x2, y2;
    int x, y, v, raggio;
    int esito;
    Esagono** mappa = NULL;


    while((esito = scanf("%s", istruzione)) != EOF) {
      if (strcmp(istruzione, "init") == 0) {
        esito = scanf("%d %d", &num_colonne, &num_righe);
        if (num_colonne > 0 && num_righe > 0) {
          mappa = init(num_colonne, num_righe);
          printf("OK\n");
        }
      }
      if (strcmp(istruzione, "travel_cost") == 0) {
        esito = scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        if (mappa != NULL && 
        x1 >= 0 && x1 < num_colonne && y1 >= 0 && y1 < num_righe && 
        x2 >= 0 && x2 < num_colonne && y2 >= 0 && y2 < num_righe) {
          init_esagoni(mappa, num_colonne, num_righe);
          printf("%d\n", travel_cost(x1, y1, x2, y2, mappa));
        }
        else 
          printf("-1\n");
    }
      if (strcmp(istruzione, "change_cost") == 0) {
        esito = scanf("%d %d %d %d", &x, &y, &v, &raggio);
        if (mappa != NULL && x >= 0 && x < num_colonne && y >= 0 && y < num_righe
        && v >= -10 && v <= 10 && raggio > 0) {
          init_esagoni(mappa, num_colonne, num_righe);
          change_cost(x, y, v, raggio, mappa);
          printf("OK\n");
        }
        else
          printf("KO\n");
      }
      if (strcmp(istruzione, "toggle_air_route") == 0) {
        esito = scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        if (mappa != NULL && 
        x1 >= 0 && x1 < num_colonne && y1 >= 0 && y1 < num_righe && 
        x2 >= 0 && x2 < num_colonne && y2 >= 0 && y2 < num_righe) {
          init_esagoni(mappa, num_colonne, num_righe);
          toggle_air_route(x1, y1, x2, y2, mappa);
          printf("OK\n");
        }
        else
          printf("KO\n");
      }
    }
}