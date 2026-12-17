# TP-Programmation-syst-me-2G1-TP1
Projet enseash

Ce projet implémente un shell Unix minimal nommé enseash, développé progressivement à travers plusieurs questions.
Chaque étape introduit des notions fondamentales de programmation système, comme les entrées/sorties bas niveau, la création de processus et la gestion de la terminaison des processus.

Question 1 — Message d'accueil et affichage du prompt
Objectif :

Au démarrage, le shell doit :

afficher un message d'accueil,
indiquer comment quitter le shell,
puis afficher un prompt invitant l'utilisateur à saisir des commandes.
Principe de mise en œuvre :

Cette question porte sur la gestion basique des sorties à l'aide d'appels système bas niveau.

La sortie est écrite directement sur STDOUT avec write().
Aucune fonction d'E/S de plus haut niveau, comme printf, n'est utilisée.
Aucune saisie utilisateur n'est traitée à ce stade.
Résultat

Sortie du shell

Question 2 — Lecture et exécution de commandes simples
Q2a — Lecture de la saisie utilisateur

Le shell attend la saisie de l'utilisateur avec l'appel système :

read(STDIN_FILENO, buffer, size);

Points clés :

La saisie est lue sur l'entrée standard (STDIN) avec l'appel système read().
Le nombre d'octets lus est conservé, puis vérifié pour détecter les cas particuliers (par exemple EOF).
Le caractère de retour à la ligne (\n), produit par l'appui sur Entrée, est supprimé.
Le contenu du buffer devient une chaîne C valide grâce à l'ajout du caractère de fin de chaîne (\0).
À ce stade, seules les commandes simples sans arguments sont prises en charge.

Q2b — Exécution d'une commande

Pour exécuter une commande, le shell s'appuie sur les mécanismes de création et d'exécution de processus fournis par les systèmes Unix.

Le déroulement de l'exécution est le suivant :

fork() crée un processus fils.
Le processus fils remplace son code par la commande demandée grâce à execlp().
Le processus père attend la fin du fils avec wait().

Cette séparation garantit que :

le shell lui-même continue de tourner,
la commande exécutée tourne de manière indépendante dans le processus fils.
Q2c — Boucle de commandes

La logique d'exécution du shell se trouve dans une boucle infinie (while(1)) :

Le prompt s'affiche au début de chaque itération.
La saisie de l'utilisateur est lue et traitée à chaque itération.
Chaque commande s'exécute indépendamment dans un processus fils.
Une fois la commande exécutée, le shell revient au prompt et attend une nouvelle saisie.

Le shell peut ainsi traiter des commandes en continu jusqu'à ce qu'on le termine explicitement.

Question 3 — Gestion de exit et de Ctrl+D
Objectif :

Le shell doit se terminer proprement dans deux cas :

quand l'utilisateur saisit la commande exit,
quand read() renvoie 0, ce qui signale une fin de fichier (Ctrl+D).

Dans les deux cas, le shell affiche un message de fin avant de quitter.

Utilisation de google(copilot) pour le code

Question 4 — Affichage du statut de terminaison de la commande

Objectif :
Après l'exécution d'une commande, le shell met à jour son prompt pour indiquer comment s'est terminée la commande précédente.

Analyse de la terminaison :
Quand une commande se termine, le processus père récupère son statut de terminaison avec l'appel système :

wait(status)   //ligne du programme qui assure cela

Avec Linux, il existe 2 cas de terminaison

- Terminaison normale (la commande se termine par return ou exit()) :
Chaque commande renvoie un code de sortie à la fin de son exécution :

Un code de sortie égal à 0 signifie que la commande s'est exécutée avec succès.
Un code de sortie différent de 0 signifie qu'une erreur s'est produite pendant l'exécution.

Par exemple :
La commande true réussit toujours et renvoie donc le code de sortie 0.
La commande false échoue toujours et renvoie donc le code de sortie 1.
Si une commande n'existe pas ou ne peut pas être exécutée, elle renvoie aussi un code de sortie non nul.

Sortie du shell

Ce comportement permet au shell d'indiquer si la dernière commande a réussi ou échoué.

- Terminaison par un signal : le shell détecte et signale une commande qui se termine anormalement, c'est-à-dire interrompue par un signal (par exemple une erreur de segmentation ou un kill).

Pour tester ce comportement, on lance depuis le shell un programme dédié, test_signal_q4.

Ce programme :

récupère son propre identifiant de processus avec getpid(),
entre dans une boucle infinie,
affiche régulièrement son PID pour montrer qu'il est en cours d'exécution,
ne peut être arrêté que par un signal venant de l'extérieur.

Tant qu'aucun signal n'est envoyé, le programme s'exécute normalement.

On utilise deux terminaux :

Sortie du shell
On lance le programme test_signal_q4 depuis enseash.
Le shell montre que le processus est en cours d'exécution et affiche son PID en boucle.

On termine le processus manuellement avec la commande :  la ligne qui permet d'exécuter cette commande est 
kill -9 <pid>     avec <pid> correspond au PID affiché par le programme en cours d'exécution.
Une fois le signal reçu :

le programme s'arrête immédiatement,
le contrôle revient au shell,
le prompt est mis à jour pour indiquer une terminaison par signal.

Le shell affiche :
         enseash [sign:9] %

le processus ne s'est pas terminé normalement,
il a été interrompu par le signal numéro 9 (SIGKILL).






