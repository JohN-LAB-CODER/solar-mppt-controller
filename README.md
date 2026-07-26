# Solar MPPT Controller (Perturb & Observe)

Contrôleur de charge solaire MPPT (Maximum Power Point Tracking) basé sur
l'algorithme **Perturb & Observe (P&O)**, conçu pour être porté sur STM32.
Le projet est développé et validé entièrement en simulation (sans matériel),
en trois étapes : modélisation MATLAB, implémentation C++ testée sur PC,
puis simulation Proteus (STM32 + circuit de puissance virtuel).

## Ce que ce projet démontre

- Modélisation physique d'un panneau photovoltaïque (équation à une diode,
  résolution numérique par Newton-Raphson)
- Conception d'un algorithme de contrôle (P&O) et compréhension de ses
  limites (oscillation à pas fixe autour du MPP)
- Portage d'un algorithme validé en MATLAB vers une classe C++ structurée,
  pensée pour un contexte embarqué (pas d'allocation dynamique, bornage
  de sécurité des sorties)
- Mise en place d'un banc de test C++ autonome (CMake), reproductible sans
  matériel, avec vérification automatique de la convergence

## Structure du dépôt

```
include/
  MPPTController.hpp   # Classe de controle MPPT (algo P&O)
  PanelModel.hpp        # Modele de panneau solaire (banc de test uniquement)
src/
  MPPTController.cpp    # Implementation de l'algo P&O
  main.cpp               # Banc de test : fait converger le controleur
matlab/
  solar_iv_model.m       # Etape 1 : validation du modele physique du panneau
  mppt_po.m               # Etape 2 : validation de l'algo P&O en MATLAB
CMakeLists.txt
```

## Compiler et exécuter

Prérequis : `cmake`, `g++` (ou tout compilateur C++17).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/test_mppt
```

Sortie attendue : un tableau d'itérations (tension, courant, puissance)
montrant la convergence de la tension de consigne vers le point de
puissance maximale (~17-18V, ~19W pour le panneau simulé), suivi de :

```
[OK] Convergence validee : V_final=18.00V (attendu ~17.5V +/-2.0V), P_final=19.05W
```

## Validation MATLAB (en amont du C++)

Les scripts dans `matlab/` documentent la démarche de validation qui a
précédé le portage en C++ :

1. `solar_iv_model.m` : trace les courbes I-V et P-V d'un panneau
   (modèle à une diode, 36 cellules en série) pour vérifier que le
   modèle physique est réaliste (Voc ≈ 21.5V, MPP ≈ 18.7W).
2. `mppt_po.m` : fait tourner l'algorithme P&O sur ce modèle et trace
   sa convergence, avant tout portage en C++.

## Choix de conception et limites connues

- **Newton-Raphson plutôt qu'une itération à point fixe** pour résoudre
  l'équation implicite du modèle de panneau : la méthode à point fixe
  s'est révélée instable (oscillations divergentes) pour ce système.
- **P&O à pas fixe** : simple à implémenter et à porter sur cible embarquée,
  mais oscille légèrement autour du MPP au lieu de s'y stabiliser
  parfaitement. Une amélioration future possible est un pas adaptatif
  (grand pas loin du MPP, petit pas à proximité) ou une zone morte sur
  la variation de puissance.
- **`float` partout** plutôt que virgule fixe : plus lisible pour ce projet
  de démonstration ; une version « production » sur STM32F103 (pas de FPU
  matérielle) gagnerait en performance avec une implémentation en virgule
  fixe (`int32_t` mis à l'échelle).

## Prochaines étapes

- Portage du firmware sur STM32 (lecture ADC réelle, sortie PWM) via
  STM32CubeIDE
- Simulation du circuit complet (STM32 + MOSFET + panneau virtuel) dans
  Proteus, pour une démonstration visuelle sans matériel physique

## Licence

MIT — libre d'utilisation, de modification et de réutilisation.
