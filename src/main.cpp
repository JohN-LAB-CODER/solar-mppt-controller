// main.cpp
// Banc de test logiciel : fait tourner MPPTController sur un PanelModel
// simule, sans aucun materiel. Sert de preuve reproductible (GitHub / CI)
// que l'algo converge bien vers le MPP attendu (~17-18V, ~18.7W).

#include <cstdio>
#include <cmath>
#include "MPPTController.hpp"
#include "PanelModel.hpp"

int main()
{
    // Meme panneau que dans les etapes MATLAB (Voc ~21.5V, MPP ~18.7W)
    PanelModel panneau(1.2f, 2.5e-7f, 1.5f, 0.0259f, 36, 0.5f);

    // Meme configuration d'algo qu'en MATLAB : pas=0.5V, depart a 5V
    MPPTController mppt(0.5f, 5.0f, 0.0f, 22.0f);

    const int NB_ITER = 60;
    float v_ref = 5.0f;

    printf("iter\tV(V)\tI(A)\tP(W)\n");

    float v_final = v_ref;
    float p_final = 0.0f;

    for (int k = 0; k < NB_ITER; ++k) {
        float I = panneau.courantPour(v_ref);
        float P = v_ref * I;

        printf("%d\t%.2f\t%.3f\t%.2f\n", k, v_ref, I, P);

        v_final = v_ref;
        p_final = P;

        v_ref = mppt.update(v_ref, I);
    }

    // --- Verification automatique (equivalent d'un test unitaire) ---
    // On attend une convergence proche du MPP theorique (~17-18V, ~18-19W)
    const float V_MPP_ATTENDU = 17.5f;
    const float TOLERANCE_V   = 2.0f;   // marge pour l'oscillation du P&O a pas fixe

    if (std::fabs(v_final - V_MPP_ATTENDU) <= TOLERANCE_V) {
        printf("\n[OK] Convergence validee : V_final=%.2fV (attendu ~%.1fV +/-%.1fV), P_final=%.2fW\n",
               v_final, V_MPP_ATTENDU, TOLERANCE_V, p_final);
        return 0;
    } else {
        printf("\n[ECHEC] Pas de convergence : V_final=%.2fV (attendu ~%.1fV +/-%.1fV)\n",
               v_final, V_MPP_ATTENDU, TOLERANCE_V);
        return 1;
    }
}
