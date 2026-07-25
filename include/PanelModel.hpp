// PanelModel.hpp
#pragma once
#include <cmath>

// Modele de panneau solaire (equation a une diode, Ns cellules en serie).
// Sert UNIQUEMENT de banc de test pour valider MPPTController sans
// materiel physique. Sur le vrai STM32, cette classe n'existe pas :
// elle est remplacee par une vraie lecture ADC.
class PanelModel {
public:
    PanelModel(float Iph, float Isat, float n, float Vt,
               int Ns, float Rs)
        : Iph_(Iph), Isat_(Isat), n_(n), Vt_(Vt), Ns_(Ns), Rs_(Rs) {}

    // Renvoie le courant I produit par le panneau pour une tension V donnee
    // (meme methode Newton-Raphson que l'etape 1 en MATLAB)
    float courantPour(float V) const
    {
        float Ik = Iph_;
        float denom = static_cast<float>(Ns_) * n_ * Vt_;

        for (int iter = 0; iter < 30; ++iter) {
            float expTerm = expf((V + Ik * Rs_) / denom);
            float f  = Iph_ - Isat_ * (expTerm - 1.0f) - Ik;
            float df = -Isat_ * (Rs_ / denom) * expTerm - 1.0f;
            Ik = Ik - f / df;
        }
        return (Ik > 0.0f) ? Ik : 0.0f;
    }

private:
    float Iph_;
    float Isat_;
    float n_;
    float Vt_;
    int   Ns_;
    float Rs_;
};
