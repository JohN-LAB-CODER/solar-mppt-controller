// MPPTController.cpp
#include "MPPTController.hpp"

MPPTController::MPPTController(float pas_tension, float v_init,
                                 float v_min, float v_max)
    : pas_(pas_tension),
      v_ref_(v_init),
      v_prec_(v_init),
      p_prec_(0.0f),
      v_min_(v_min),
      v_max_(v_max),
      premierAppel_(true)
{
}

float MPPTController::update(float V_mesure, float I_mesure)
{
    float P = V_mesure * I_mesure;

    // Au tout premier appel, on n'a pas encore de "precedent" valable :
    // on memorise juste l'etat courant et on ne bouge pas la consigne.
    // (equivalent du V_prec = V_ref ; P_prec = ... avant la boucle en MATLAB)
    if (premierAppel_) {
        v_prec_ = v_ref_;
        p_prec_ = P;
        premierAppel_ = false;
        return v_ref_;
    }

    float v_suivant;

    // --- Coeur de l'algo P&O (identique a la version MATLAB) ---
    if (P > p_prec_) {
        if (v_ref_ > v_prec_) {
            v_suivant = v_ref_ + pas_;   // on continue dans le meme sens
        } else {
            v_suivant = v_ref_ - pas_;
        }
    } else {
        if (v_ref_ > v_prec_) {
            v_suivant = v_ref_ - pas_;   // on inverse le sens
        } else {
            v_suivant = v_ref_ + pas_;
        }
    }

    // --- Securite : la consigne ne doit jamais sortir de [v_min_, v_max_]
    // (evite d'envoyer une valeur absurde au PWM en cas de mesure aberrante)
    if (v_suivant > v_max_) v_suivant = v_max_;
    if (v_suivant < v_min_) v_suivant = v_min_;

    // --- Mise a jour de l'etat pour le prochain appel ---
    v_prec_ = v_ref_;
    p_prec_ = P;
    v_ref_  = v_suivant;

    return v_ref_;
}
