// MPPTController.hpp
#pragma once
#include <cstdint>

// Controleur MPPT base sur l'algorithme Perturb & Observe (P&O).
// Ne connait rien du panneau a l'avance : reagit uniquement aux
// mesures V/I fournies a chaque appel de update().
class MPPTController {
public:
    // pas_tension : increment de tension de consigne (V) a chaque appel
    // v_init      : tension de consigne de depart (V)
    // v_min/v_max : bornes de securite de la consigne (V), ex: [0, Voc]
    explicit MPPTController(float pas_tension, float v_init,
                             float v_min = 0.0f, float v_max = 22.0f);

    // A appeler periodiquement (ex: dans le timer ou la boucle principale)
    // Entrees : tension et courant mesures par l'ADC
    // Sortie  : nouvelle tension de consigne a appliquer au PWM
    float update(float V_mesure, float I_mesure);

    // Lecture seule, utile pour debug/UART
    float getTensionConsigne() const { return v_ref_; }
    float getDernierePuissance() const { return p_prec_; }

private:
    float pas_;         // increment de tension (V)
    float v_ref_;        // tension de consigne courante
    float v_prec_;       // tension de consigne precedente
    float p_prec_;       // derniere puissance mesuree
    float v_min_;        // borne basse de securite (V)
    float v_max_;        // borne haute de securite (V)

    bool premierAppel_;  // pour initialiser proprement au 1er appel
};
