% ============================================================
% Etape 2 : algorithme MPPT Perturb & Observe (P&O)
% L'algo ne connait PAS Iph/Isat a l'avance : il ne fait que
% mesurer V et I a chaque pas, comme le ferait le STM32 reel.
% ============================================================

% --- Parametres du panneau (identiques a l'etape 1) ---
Iph = 1.2;
Isat = 2.5e-7;
n = 1.5;
Vt = 0.0259;
Ns = 36;
Rs = 0.5;

% --- Fonction "capteur" : donne I pour une tension V donnee ---
% (simule ce que l'ADC du STM32 lirait reellement)
mesurer_courant = @(V) newton_courant(V, Iph, Isat, n, Vt, Ns, Rs);

% --- Parametres de l'algo P&O ---
pas = 0.5;          % increment de tension (V) a chaque iteration
Nb_iter = 60;        % nombre d'iterations de l'algo
V_ref = 5;           % tension de depart (loin du MPP expres, pour voir la convergence)

% --- Historique pour trace ---
V_hist = zeros(1, Nb_iter);
P_hist = zeros(1, Nb_iter);

V_prec = V_ref;
I_prec = mesurer_courant(V_prec);
P_prec = V_prec * I_prec;

for k = 1:Nb_iter
    I = mesurer_courant(V_ref);
    P = V_ref * I;

    % --- Coeur de l'algo P&O ---
    if P > P_prec
        if V_ref > V_prec
            V_next = V_ref + pas;   % on continue dans le meme sens
        else
            V_next = V_ref - pas;
        end
    else
        if V_ref > V_prec
            V_next = V_ref - pas;   % on inverse le sens
        else
            V_next = V_ref + pas;
        end
    end

    % --- Sauvegarde pour la trace ---
    V_hist(k) = V_ref;
    P_hist(k) = P;

    % --- Mise a jour pour l'iteration suivante ---
    V_prec = V_ref;
    P_prec = P;
    V_ref = V_next;
end

% --- Affichage de la convergence ---
figure;
subplot(2,1,1);
plot(1:Nb_iter, V_hist, '-o');
xlabel('Iteration'); ylabel('Tension (V)');
title('Convergence de la tension vers le MPP'); grid on;

subplot(2,1,2);
plot(1:Nb_iter, P_hist, '-o');
xlabel('Iteration'); ylabel('Puissance (W)');
title('Puissance extraite au fil des iterations'); grid on;

fprintf('Tension finale : %.2f V, Puissance finale : %.2f W\n', V_hist(end), P_hist(end));

% ============================================================
% Fonction locale : resout I pour une tension V donnee
% (meme methode Newton-Raphson que l'etape 1, reutilisee ici
% comme un "capteur virtuel" independant de l'algo P&O)
% ============================================================
function I = newton_courant(V, Iph, Isat, n, Vt, Ns, Rs)
    Ik = Iph;
    for iter = 1:30
        expTerm = exp((V + Ik*Rs)/(Ns*n*Vt));
        f  = Iph - Isat*(expTerm - 1) - Ik;
        df = -Isat*(Rs/(Ns*n*Vt))*expTerm - 1;
        Ik = Ik - f/df;
    end
    I = max(Ik, 0);
end
