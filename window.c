/* Dans cette version : 
      - J'essaie de gérer la colllision avec les bonus (pas fonctionnel)
      - J'essaie de régler la collision avec la nourriture (ça s'est amélioré mais c'est pas encore bon)
*/
/*!\file window.c 
 * \brief Utilisation du raster DIY comme pipeline de rendu 3D. Cet
 * exemple montre l'affichage d'une laby de cubes.
 * \author Farès BELHADJ, amsi@up8.edu
 * \date December 02, 2021.
 */
#include <assert.h>
/* inclusion des entêtes de fonctions de gestion de primitives simples
 * de dessin. La lettre p signifie aussi bien primitive que
 * pédagogique. */
#include <GL4D/gl4dp.h>
/* inclure la bibliothèque de rendu DIY */
#include "pacman.h"

/* inclusion des entêtes de fonctions de création et de gestion de
 * fenêtres système ouvrant un contexte favorable à GL4dummies. Cette
 * partie est dépendante de la bibliothèque SDL2 */
#include <GL4D/gl4duw_SDL2.h>
#include <time.h>

/* protos de fonctions locales (static) */
static void init(void);
static void idle(void);
static void draw(void);
static void keyd(int keycode);
static void keyu(int keycode);
static void sortie(void);
void restart();


/*!\brief une surface représentant un cube */
static surface_t * _cube = NULL;
static surface_t * _cube1 = NULL;
static surface_t * _cube2 = NULL;
static float _cubeSize = 3.0f;

static surface_t *_sphere = NULL;
static surface_t *_sphere_bonus1 = NULL;
static surface_t *_sphere_bonus2 = NULL;

/* des variable d'états pour activer/désactiver des options de rendu */
static int _use_tex = 1, _use_color = 1, _use_lighting = 1;
int vue_camera = 0; 

/* structure perso pour les coordonnées de nos personnages (pacman et les fantômes) */
typedef struct perso_t perso_t;
struct perso_t {
  float x, y, z;
};

perso_t _enemy1 = {0.0f, -20.0f, -9.5f};
perso_t _enemy2 = {4.0f, -20.0f, -9.5f};
perso_t _enemy3 = {-4.0f, -20.0f, -9.5f};
perso_t _pacman = {-22.0f, 22.0f, 22.0};
perso_t _bonus1 = {-4.0f, -20.0, -20.0f};
perso_t _bonus2 = {20.0f, 8.0, 14.2f};

enum {
  VK_RIGHT = 0,
  VK_UP,
  VK_LEFT,
  VK_DOWN,
  VK_SIZEOF
};

/* clavier virtuel */
int _vkeyboard[VK_SIZEOF] = {0, 0, 0, 0};

/* Cas de mouvements des fantômes */
int move_enemy1 = 1, move_enemy2=0, move_enemy3 = 2;
int score = 0;
int collision_enemy = 0;

static int _labyW = 23;
static int _labyH = 23;
/* on créé une laby de positions où il y aura des cubes */

static int _laby[] = {
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
  1, 0, 1, 2, 1, 0, 1, 2, 1, 0, 0, 0, 0, 0, 1, 2, 1, 0, 1, 2, 1, 0, 1,
  1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1,
  1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
  1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 2, 1, 2, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 2, 2, 1, 0, 1, 0, 1, 2, 2, 2, 1, 0, 1, 0, 1, 2, 2, 2, 2, 2,
  1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1,
  1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1,
  1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 1,
  1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
  1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1,
  1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 
  1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1,
  1, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1,
  1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};


  
/*!\brief paramètre l'application et lance la boucle infinie. */
int main(int argc, char ** argv) {
  /* tentative de création d'une fenêtre pour GL4Dummies */
  if(!gl4duwCreateWindow(argc, argv, /* args du programme */
			 "Pacman3D_Louiza", /* titre */
			 10, 10, 800, 600, /* x, y, largeur, heuteur */
			 GL4DW_SHOWN) /* état visible */) {
    /* ici si échec de la création souvent lié à un problème d'absence
     * de contexte graphique ou d'impossibilité d'ouverture d'un
     * contexte OpenGL (au moins 3.2) */
    return 1;
  }
  init();
  /* mettre en place la fonction d'interception clavier touche pressée */
  gl4duwKeyDownFunc(keyd);
  /* mettre en place la fonction d'interception clavier touche relachée */
  gl4duwKeyUpFunc(keyu);
  /* mettre en place la fonction idle (simulation, au sens physique du terme) */
  gl4duwIdleFunc(idle);
  /* mettre en place la fonction de display */
  gl4duwDisplayFunc(draw);
  /* boucle infinie pour éviter que le programme ne s'arrête et ferme
   * la fenêtre immédiatement */
  gl4duwMainLoop();
  return 0;
}

/*!\brief init de nos données, spécialement les trois surfaces
 * utilisées dans ce code */
void init(void) {
  GLuint id;
  GLuint id_sphere;
  vec4 r = {1, 0, 0, 1}, g = {0, 1, 0, 1}, b = {0, 0, 1, 1}, e = {1,0,0,0}, p={0, 1, 0, 0}, m={0, 1, 1, 0};
  /* création d'un screen GL4Dummies (texture dans laquelle nous
   * pouvons dessiner) aux dimensions de la fenêtre.  IMPORTANT de
   * créer le screen avant d'utiliser les fonctions liées au
   * textures */
  gl4dpInitScreen();
  /* Pour forcer la désactivation de la synchronisation verticale */
  SDL_GL_SetSwapInterval(1);
  /* on créé le cube */
  _cube   =   mk_cube();    
  _cube1  = mk_cube();
  _cube2  = mk_cube();
  _sphere_bonus1 = mk_sphere(10, 10);
  _sphere_bonus2 = mk_sphere(10, 10);
  _sphere =  mk_sphere(12, 6);
  

  /* on change la couleur */
  _cube->dcolor = b; 
  _cube1->dcolor = g; 
  _cube2->dcolor = e; 
  _sphere_bonus1->dcolor = p;
  _sphere_bonus2->dcolor = m;
  _sphere->dcolor = r;
  /* on leur rajoute la texture */
  id = get_texture_from_BMP("images/ghosts.bmp");
  id_sphere = get_texture_from_BMP("images/pacman.bmp");

  set_texture_id(  _cube, id);
  set_texture_id(  _cube1, id);
  set_texture_id(  _cube2, id);
  set_texture_id(  _sphere, id_sphere);
  set_texture_id(  _sphere_bonus1, id);
  set_texture_id(  _sphere_bonus2, id);
  /* si _use_tex != 0, on active l'utilisation de la texture */
  if(_use_tex) {
    enable_surface_option(  _cube, SO_USE_TEXTURE);
    enable_surface_option(  _cube1, SO_USE_TEXTURE);
    enable_surface_option(  _cube2, SO_USE_TEXTURE);
    enable_surface_option(  _sphere, SO_USE_TEXTURE);
    enable_surface_option(  _sphere_bonus1, SO_USE_TEXTURE);
    enable_surface_option(  _sphere_bonus2, SO_USE_TEXTURE);
  }
  /* si _use_lighting != 0, on active l'ombrage */
  if(_use_lighting) {
    enable_surface_option(  _cube, SO_USE_LIGHTING);
    enable_surface_option(  _cube1, SO_USE_LIGHTING);
    enable_surface_option(  _cube2, SO_USE_LIGHTING);
    enable_surface_option(  _sphere, SO_USE_LIGHTING);
  }
  /* mettre en place la fonction à appeler en cas de sortie */
  atexit(sortie);
}

/*!\brief la fonction appelée à chaque idle. */
void idle(void) {
  /* on va récupérer le delta-temps */
  static double t0 = 0.0; // le temps à la frame précédente
  double t, dt;
  t = gl4dGetElapsedTime();
  dt = (t - t0) / 1000.0; // diviser par mille pour avoir des secondes
  // pour le frame d'après, je mets à jour t0
  t0 = t;
  
  /*int li, col;
  col = (int)((_pacman.x + _cubeSize * _labyW /2) / _cubeSize);
  li  = (int)((_pacman.z + _cubeSize * _labyH /2) / _cubeSize);*/

  /* Déplacment du pacman selon les touches pressés */
    if(_vkeyboard[VK_RIGHT]) {
      /*if (_laby[(col + _labyH / 2) * _labyW + li + _labyW / 2] == 1)
      { 
        _pacman.x -= 0.0f * dt; 
        printf("COLLISION RIGHT! à [%d, %d]\n", col, li);
      }
      else*/
        _pacman.x -= -5.0f * dt; 
    } 
    if(_vkeyboard[VK_UP]) { 
      /*if (_laby[(col + _labyH / 2) * _labyW + li + _labyW / 2] == 1)
      {
        _pacman.z -= 0.0f * dt; 
        printf("COLLISION UP! \n");
      }
      else*/
      _pacman.z -= 5.0f * dt;
    }

    if(_vkeyboard[VK_LEFT]) {
      /*if (_laby[(col + _labyH / 2) * _labyW + li + _labyW / 2] == 1)
      {
        _pacman.x += 0.0f * dt; 
        printf("COLLISION LEFT! \n");
      }
      else*/
      _pacman.x += -5.0f * dt; 
    }

    if(_vkeyboard[VK_DOWN]) {
      /*if (_laby[(col + _labyH / 2) * _labyW + li + _labyW / 2] == 1)
      {
        _pacman.z += 0.0f * dt;
        printf("COLLISION DOWN ! \n");
      }
      else*/
      _pacman.z += 5.0f * dt; 
    }
}


/*!\brief la fonction appelée à chaque display. */
void draw(void) {
  vec4 r = {1, 0, 0, 1}, b = {0, 0, 1, 1}, d = {1, 1, 1, 0}, g = {1, 0, 1, 1};
  /* on va récupérer le delta-temps */
  static double t0 = 0.0; // le temps à la frame précédente
  double t, dt;
  t = gl4dGetElapsedTime();
  dt = (t - t0) / 1000.0; // diviser par mille pour avoir des secondes
  // pour le frame d'après, je mets à jour t0
  t0 = t;
  /* fin de récupération de delta-temps */
  static float a = 0.0f; 
  float model_view_matrix[16], projection_matrix[16], nmv[16];
  /* effacer l'écran et le buffer de profondeur */
  gl4dpClearScreen();
  clear_depth_map();
  /* des macros facilitant le travail avec des matrices et des
   * vecteurs se trouvent dans la bibliothèque GL4Dummies, dans le
   * fichier gl4dm.h */
  /* charger un frustum dans projection_matrix */
  MFRUSTUM(projection_matrix, -0.05f, 0.05f, -0.05f, 0.05f, 0.1f, 1000.0f);
  /* charger la matrice identité dans model-view */
  MIDENTITY(model_view_matrix);

  
  if (vue_camera == 0)
    /* on place la caméra en arrière-haut, elle regarde le centre de la scène */
    lookAt(model_view_matrix, 0, 75, 0, 0, 0, 0, 0, 0, -1);
  else 
    /* On permet une vue isométrique */
    lookAt(model_view_matrix, -8, 90, 15, 0, 0, 0, 0, 1, 0);


  /*************************************************labyrinthe*******************************************/
  /* pour centrer la laby par rapport au monde */
  float cX = -_cubeSize * _labyW / 2.1f;
  float cZ = -_cubeSize * _labyH / 2.1f;

  /* on change la couleur */
  _cube->dcolor = b; 
  _sphere->dcolor = r;
  /* pour toutes les cases de la laby, afficher une sphere quand il y a 
   * un 0 dans la laby */
  for(int i = 0; i < _labyW; ++i) {
    for(int j = 0; j < _labyH; ++j) {
      if(_laby[i * _labyW + j] == 0) {

        memcpy(nmv, model_view_matrix, sizeof nmv);
        translate(nmv, _cubeSize * j + cX, 3.0f, _cubeSize * i + cZ);
        scale(nmv, 0.6f, 0.6f, 0.6f);
        transform_n_rasterize(_sphere, nmv, projection_matrix);

        /* Détecter de la collision entre pacman et nos pièces */
        if ((_pacman.x + 3.0 >= _cubeSize * j + cX) && (_pacman.x - 3.0 <= _cubeSize * j + cX) && (_pacman.z + 2.0) >= (_cubeSize * i + cZ - 4.0f) && (_pacman.z - 1.0) < (_cubeSize * i + cZ - 4.0f)) {
            /* Ça rentre dans la boucle et ça efface des pièces mais pas à la bonne position */ 
          _laby[i * _labyW + j] = 2 ;
          score += 1;
        }
      }
    
  

  /* pour toutes les cases de la laby, afficher un cube quand il y a
   * un 1 dans la laby */
      if(_laby[i * _labyW + j] == 1) {
	      memcpy(nmv, model_view_matrix, sizeof nmv);
	      translate(nmv, _cubeSize * j + cX, 3.0f, _cubeSize * i + cZ);
	      scale(nmv, _cubeSize / 2.3f, _cubeSize / 2.3f, _cubeSize / 2.3f);
	      transform_n_rasterize(_cube, nmv, projection_matrix);
      }
    }
  }
      /*************************************************Personnages*******************************************/
   /* on dessine le perso _pacman*/
  _sphere->dcolor = d; 
  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _pacman.x, _pacman.y, _pacman.z);
  scale(nmv, 0.7f, 0.7f, 0.7f);
  transform_n_rasterize(_sphere, nmv, projection_matrix);
  
  /* on dessine les perso _enemy*/
  /* on change la couleur */
  _cube1->dcolor = g;
  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _enemy1.x, _enemy1.y, _enemy1.z + 1.5f);
  scale(nmv, _cubeSize / 2.0f, _cubeSize / 2.0f, _cubeSize / 2.0f);
  transform_n_rasterize(_cube1, nmv, projection_matrix);

  _cube2->dcolor = d; 
  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _enemy2.x, _enemy2.y, _enemy2.z + 1.5f);
  scale(nmv, _cubeSize / 2.0f, _cubeSize /2.0f, _cubeSize /2.0f);
  transform_n_rasterize(_cube2, nmv, projection_matrix);

  _cube->dcolor = r; 
  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _enemy3.x, _enemy3.y, _enemy3.z + 1.5f);
  scale(nmv, _cubeSize / 2.0f, _cubeSize / 2.0f, _cubeSize / 2.0f);
  transform_n_rasterize(_cube, nmv, projection_matrix);


  /* on dessine les perso _enemy*/
  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _bonus1.x, _bonus1.y, _bonus1.z);
  scale(nmv, 1.0f, 1.0f, 1.0f);
  transform_n_rasterize(_sphere_bonus1, nmv, projection_matrix);

  memcpy(nmv, model_view_matrix, sizeof nmv);
  translate(nmv, _bonus2.x, _bonus2.y, _bonus2.z);
  scale(nmv, 0.7f, 0.7f, 0.7f);
  transform_n_rasterize(_sphere_bonus2, nmv, projection_matrix);


    /* Déplacement des fantômes selon le cas */
  if (move_enemy1 == 0) _enemy1.z += 0.05f; /*vers le bas */
  if (move_enemy1 == 1) _enemy1.x -= 0.05f; /*vers la gauche */
  if (move_enemy1 == 2) _enemy1.z -= 0.05f; /*vers le haut */
  if (move_enemy1 == 3) _enemy1.x += 0.05f; /*vers la droite */
  if (move_enemy1 == 4) {  _enemy1.x += 0.0f;       /* etat immobile */
                           _enemy1.z += 0.0f; 
                        }

  if (move_enemy2 == 0) _enemy2.z += 0.05f; /*vers le bas */
  if (move_enemy2 == 1) _enemy2.x -= 0.05f; /*vers la gauche */
  if (move_enemy2 == 2) _enemy2.z -= 0.05f; /*vers le haut */
  if (move_enemy2 == 3) _enemy2.x += 0.05f; /*vers la droite */
  if (move_enemy2 == 4) { _enemy2.x -= 0.0f;        /* etat immobile */
                          _enemy2.z -= 0.0f; 
                        } 


  if (move_enemy3 == 0) _enemy3.z += 0.05f; /*vers le bas */
  if (move_enemy3 == 1) _enemy3.x -= 0.05f; /*vers la gauche */
  if (move_enemy3 == 2) _enemy3.z -= 0.05f; /*vers le haut */
  if (move_enemy3 == 3) _enemy3.x += 0.05f; /*vers la droite */
  if (move_enemy3 == 4) { _enemy3.x += 0.0f;        /* etat immobile */
                          _enemy3.z += 0.0f; 
                        } 


  if ((_pacman.x + _cubeSize >= _enemy1.x) && (_pacman.x - _cubeSize <= _enemy1.x) && (_pacman.z + _cubeSize) >= (_enemy1.z) && (_pacman.z - _cubeSize) <= (_enemy1.z)) {
    printf("collision enemy1 \n"); //je fais un printf en premier lieu pour tester à quel moment il rentre dans la boucle
    collision_enemy += 1;
    restart();
  }

  /* Gérer les collisions du pacman et du fantôme */
  if ((_pacman.x + _cubeSize >= _enemy2.x) && (_pacman.x - _cubeSize<= _enemy2.x) && (_pacman.z + _cubeSize) >= (_enemy2.z) && (_pacman.z - _cubeSize) <= (_enemy2.z)) {
    printf("collision enemy2 \n");
    collision_enemy += 1;
    restart();
  }

  if ((_pacman.x + _cubeSize >= _enemy3.x) && (_pacman.x - _cubeSize <= _enemy3.x) && (_pacman.z + _cubeSize) >= (_enemy3.z) && (_pacman.z - _cubeSize) <= (_enemy3.z)) {
    printf("collision enemy3 \n");
    collision_enemy += 1;
    restart();
  }

  if (collision_enemy == 3) {
    printf("Dommage vous avez perdu, votre score est : %d \n", score);
    sortie();
  }

  if (score >= 400) {
    printf("Félicitation, votre score est : %d \n", score);
  }

  /* Ajout de la condition de collision avec le onus */
  if ((_pacman.x + 0.1 >= _bonus1.x) && (_pacman.x - 1.5 <= _bonus1.x) && (_pacman.z >= _bonus1.z) && (_pacman.z <= _bonus1.z)) {
          printf("COLLISION BONUS 1");
          score += 20;
  }
  

  /* déclarer qu'on a changé des pixels du screen (en bas niveau) */
  gl4dpScreenHasChanged();
  /* fonction permettant de raffraîchir l'ensemble de la fenêtre*/
  gl4dpUpdateScreen(NULL);
  a += 0.1f * 360.0f * dt;
}

/* La fonction qui nous permettra d'avoir une deuxième chance pour rejouer */
void restart() {
  _pacman.x = -22.0f ;
  _pacman.y = 22.0f ;
  _pacman.z = 22.0f ;

  _enemy1.x = 0.0f ;
  _enemy1.y = -20.0f ;
  _enemy1.z = -9.5f ;

  _enemy2.x = 4.0f ;
  _enemy2.y = -20.0f ;
  _enemy2.z = -9.5f ;

  _enemy3.x = -4.0f ;
  _enemy3.y = -20.0f ;
  _enemy3.z = -9.5f ;
}

/*!\brief intercepte l'événement clavier pour modifier les options. */
void keyd(int keycode) {
  switch(keycode) {
  case GL4DK_t: /* 't' la texture */
    _use_tex = !_use_tex;
    if(_use_tex) {
      enable_surface_option(  _cube, SO_USE_TEXTURE);
    } else {
      disable_surface_option(  _cube, SO_USE_TEXTURE);
    }
    break;
  case GL4DK_c: /* 'c' utiliser la couleur */
    _use_color = !_use_color;
    if(_use_color) {
      enable_surface_option(  _cube, SO_USE_COLOR);
    } else { 
      disable_surface_option(  _cube, SO_USE_COLOR);
    }
    break;
  case GL4DK_l: /* 'l' utiliser l'ombrage par la méthode Gouraud */
    _use_lighting = !_use_lighting;
    if(_use_lighting) {
      enable_surface_option(  _cube, SO_USE_LIGHTING);
    } else { 
      disable_surface_option(  _cube, SO_USE_LIGHTING);
    }
    break;
  case GL4DK_RIGHT:
    _vkeyboard[VK_RIGHT] = 1;
    break;
  case GL4DK_UP: 
    _vkeyboard[VK_UP] = 1;
    break;
  case GL4DK_LEFT: 
    _vkeyboard[VK_LEFT] = 1;
    break;
  case GL4DK_DOWN: 
    _vkeyboard[VK_DOWN] = 1;
    break;
  default: break;
  }
}

/*!\brief intercepte l'événement clavier pour modifier les options. */
void keyu(int keycode) {
  switch(keycode) {
  case GL4DK_RIGHT:
    _vkeyboard[VK_RIGHT] = 0;
    break;
  case GL4DK_UP:
    _vkeyboard[VK_UP] = 0;
    break;
  case GL4DK_LEFT:
    _vkeyboard[VK_LEFT] = 0;
    break;
  case GL4DK_DOWN:
    _vkeyboard[VK_DOWN] = 0;
    break;
  default: break;
  }
}

/*!\brief à appeler à la sortie du programme. */
void sortie(void) {
  /* on libère le cube */
  if(_cube) {
    free_surface(_cube);
    _cube = NULL;
  }

  if(_cube1) {
    free_surface(_cube);
    _cube1 = NULL;
  }

  if(_cube2) {
    free_surface(_cube);
    _cube2 = NULL;
  }

  if (_sphere)
  {
    free_surface(_sphere);
    _sphere = NULL;
  }

  if (_sphere_bonus1) {
    free_surface(_sphere_bonus1);
    _sphere_bonus1 = NULL;
  }

  if (_sphere_bonus2) {
    free_surface(_sphere_bonus2);
    _sphere_bonus2 = NULL;
  }
  /* libère tous les objets produits par GL4Dummies, ici
   * principalement les screen */
  gl4duClean(GL4DU_ALL);
}
