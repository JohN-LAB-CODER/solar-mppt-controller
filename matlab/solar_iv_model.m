% ============================================================
% Modele I-V d'un panneau solaire (modele a une diode)
% Etape 1 : validation de la courbe I-V et P-V avant l'algo MPPT
% ============================================================

% Parametres du panneau (valeurs typiques petit panneau ~20W)
Iph = 1.2;      % courant photogenere (A), depend de l'irradiance
Isat = 1e-9;    % courant de saturation de la diode (A)
n = 1.5;        % facteur d'idealite de la diode
Vt = 0.0259;    % tension thermique (V) a 25 degres C
Rs = 0.5;       % resistance serie (ohms)

% Tension de test : de 0V a Voc approximatif
V = linspace(0, 22, 200);

% Equation implicite I-V (resolue iterativement, methode simple)
I = zeros(size(V));
for k = 1:length(V)
    Ik = Iph; % estimation initiale
    for iter = 1:50
        Ik = Iph - Isat*(exp((V(k)+Ik*Rs)/(n*Vt)) - 1);
    end
    I(k) = max(Ik, 0);
end

P = V .* I;

figure;
subplot(2,1,1);
plot(V, I, 'b');
xlabel('Tension (V)'); ylabel('Courant (A)');
title('Courbe I-V'); grid on;

subplot(2,1,2);
plot(V, P, 'r');
xlabel('Tension (V)'); ylabel('Puissance (W)');
title('Courbe P-V'); grid on;

% Affichage du point de puissance maximale (MPP) pour verification
[Pmax, idx] = max(P);
fprintf('MPP : V = %.2f V, I = %.2f A, P = %.2f W\n', V(idx), I(idx), Pmax);
