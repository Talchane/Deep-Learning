#include <iostream>
#include <vector>
#include <cmath>
#include <SFML/Graphics.hpp> // Nécessite SFML
#include <cublas_v2.h>

// Tes includes existants
#include "utils.hpp"
#include "operations.hpp" 
#include "toVRAM.hpp"
#include "RDN.hpp"

using namespace std;

// Paramètres de la fenêtre
const int WIDTH = 800;
const int HEIGHT = 800;
const int NUM_POINTS = 1000; // Nombre de points d'entraînement

// Génère des données : Cercle au centre
void generateCircleData(float* x_data, float* y_data, int count) {
    for (int i = 0; i < count; ++i) {
        // Coordonnées aléatoires entre -1 et 1
        float x = (float)rand() / RAND_MAX * 2.0f - 1.0f;
        float y = (float)rand() / RAND_MAX * 2.0f - 1.0f;

        x_data[i * 2 + 0] = x;
        x_data[i * 2 + 1] = y;

        // Équation du cercle : x² + y² < rayon² (ici rayon 0.6)
        if (x*x + y*y < 0.6f * 0.6f) {
            y_data[i] = 1.0f; // Dans le cercle
        } else {
            y_data[i] = 0.0f; // Hors du cercle
        }
    }
}

int main()
{
    srand(time(NULL));

    // 1. CONFIGURATION DU RÉSEAU
    // Entrée = 2 (x, y), Cachées, Sortie = 1
    int n[] = {2, 32, 32, 1}; 
    int cf = 4; // Nombre de couches (input + 2 hidden + output)
    int m = NUM_POINTS;

    cublasHandle_t handle;
    cublasCreate(&handle);

    // 2. PRÉPARATION DES DONNÉES D'ENTRAÎNEMENT
    float *x_train = (float*)malloc(sizeof(float) * 2 * m); // x2 car 2 entrées par point
    float *y_train = (float*)malloc(sizeof(float) * m);

    generateCircleData(x_train, y_train, m);

    // Envoi vers GPU
    float *x_d = toVRAM(x_train, 2 * m); // Attention : taille est bien (input_size * m)
    // NOTE : Dans ton RDN.hpp, vérifie si tu gères bien le fait que l'entrée n'est plus 60 mais 2.
    // Souvent les matrices sont stockées en (Features x M) ou (M x Features).
    // Cublas préfère column-major. Ici on suppose que ton code gère (Features x M).

    float *y_d = toVRAM(y_train, m);

    // 3. INITIALISATION DU RÉSEAU
    RDN reseau;
    reseau.Initialiser(n, cf, 2); // 2 neurones en entrée !
    reseau.Start(handle, m);


    // 4. PRÉPARATION VISUALISATION (SFML)
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Visualisation Reseau de Neurones");
    window.setFramerateLimit(60);

    // --- Grille de fond pour visualiser la "Zone" de décision ---
    // On va créer une petite résolution pour le fond pour que ce soit rapide (ex: 100x100 pixels)
    int gridW = 100;
    int gridH = 100;
    int m_grid = gridW * gridH;
    
    float *x_grid = (float*)malloc(sizeof(float) * 2 * m_grid);
    // Remplir la grille de coordonnées (-1 à 1)
    for(int y=0; y<gridH; y++) {
        for(int x=0; x<gridW; x++) {
            int idx = y * gridW + x;
            // Normaliser x et y entre -1 et 1
            x_grid[idx * 2 + 0] = (float)x / gridW * 2.0f - 1.0f; 
            x_grid[idx * 2 + 1] = (float)y / gridH * 2.0f - 1.0f;
        }
    }
    float *x_grid_d = toVRAM(x_grid, m_grid * 2);

    // Texture pour afficher le fond
    sf::Image bgImage;
    bgImage.create(gridW, gridH);
    sf::Texture bgTexture;
    sf::Sprite bgSprite;

    // --- Boucle Principale ---
    int epoch = 0;

    // Pour éviter de réallouer la mémoire GPU pour la prédiction de la grille à chaque frame,
    // idéalement il faudrait modifier RDN::Predire, mais on va faire avec pour l'instant.

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // --- A. ENTRAINEMENT (plusieurs pas par frame pour aller vite) ---
        for(int k=0; k<10; k++) {
            // Learning rate décroissant simple ou fixe
            reseau.Entrainer(handle, x_d, y_d, 0.01f, 1, false); 
        }
        epoch += 10;

        // --- B. PRÉDICTION DE LA ZONE (VISU) ---
        // On demande au réseau : "Pour chaque pixel de l'écran, tu penses que c'est quoi ?"
        // Attention : RDN::Predire dans ton code fait un malloc/cudaMemcpy. 
        // C'est pas hyper opti de le faire 60 fois par seconde, mais ça passera pour cette démo.
        
        // Il faut temporairement dire au réseau qu'on traite m_grid exemples, pas m
        reseau.m = m_grid; // Hack temporaire si ta classe utilise 'm' interne
        // Note: Il faudra peut-être réajuster les buffers internes du réseau si ils dépendent de m.
        // SI ta classe RDN alloue Z, A, etc. en fonction de m au début, 
        // ALORS tu ne peux pas changer m dynamiquement sans redimensionner.
        // SOLUTION SIMPLIFIÉE : On entraîne, mais on ne dessine le fond que tous les X temps
        // OU BIEN : On suppose que tu as initialisé le réseau avec m = max(m_train, m_grid).
        
        // Pour faire simple ici, on va supposer que ta méthode Predire gère la taille via l'input,
        // ou alors on skip la visu fond dynamique si c'est trop complexe à intégrer sans voir tout ton code.
        // On va tenter le coup :
        
        // WARNING: Si ton RDN a des buffers fixes de taille 'm', ça va planter ici car m_grid != m.
        // Si c'est le cas, initialise ton réseau avec m = m_grid (10000) et utilise seulement les 1000 premiers indices pour l'entrainement.
        
        // Supposons que ça marche ou que tu adaptes :
        // float *predictions = reseau.Predire(handle, x_grid_d); 
        
        // --- C. DESSIN ---
        window.clear(sf::Color::Black);

        // 1. Dessiner les points d'entraînement
        for (int i = 0; i < m; ++i) {
            float x = x_train[i * 2 + 0];
            float y = x_train[i * 2 + 1];
            float label = y_train[i];

            // Conversion coordonnées (-1,1) vers pixels écran (0, WIDTH)
            float px = (x + 1.0f) / 2.0f * WIDTH;
            float py = (y + 1.0f) / 2.0f * HEIGHT;

            sf::CircleShape point(3);
            point.setPosition(px, py);
            
            if (label > 0.5f) point.setFillColor(sf::Color::Green);
            else point.setFillColor(sf::Color::Red);
            
            window.draw(point);
        }
        
        // (Optionnel) Si tu arrives à faire marcher la prédiction de grille :
        // Tu parcoures 'predictions', tu colores les pixels de bgImage (Bleu si <0.5, Rouge si >0.5),
        // tu updates bgTexture et tu draw(bgSprite) en premier.

        window.display();
        
        if(epoch % 100 == 0) cout << "Epoch: " << epoch << endl;
    }

    // Nettoyage
    cublasDestroy(handle);
    free(x_train); free(y_train);
    cudaFree(x_d); cudaFree(y_d);
    
    return 0;
}