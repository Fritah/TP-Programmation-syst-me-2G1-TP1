# TP-Programmation-syst-me-2G1-TP1

Q1. L'objectif de cette question est d'afficher 2 lignes d'accueil dans le terminal sans utilisation du printf. On va utiliser l'appel système "write"

La 1er bibliothèque importée _unistd.h_ permet d'uitliser les appels systèmes write, read, fork notamment. Pour pouvoir écrire dans le terminal, c'est fileno qui permet de faire ça.


Q.2 Dans le code, la fonction _die_ permet de vérifier quand il y a des erreurs qui sont faites lors des appels systèmes. Elles regroupe 2 choses qui sont faites dans cette situation: arrêter le programme quand il y a une erreur donc avec 1, mais également elle affiche le contexte dans lequel l'erreur est faite. 
Si _write_ renvoie -1 alors l'écriture a échoué et on appelle alors _die("write")_

Pour connaitre le nombre d'erreur de lecture, on regarde la valeur de nb_read et si ça vaut -1 alors on arrête tout et si c'est 0 alors rien n'a été lu

A partir de la fonction _execute_command_  on copie le pid  mais cela échoue comme le montre la ligne _if (pid == -1)_
La ligne _perror + _exit(EXIT_FAILURE)_ est atteinte seulement si _exelcp_ a échoué. Dans ce cas le fils affiche l'erreur et meurt. 

wait(NULL) est exécuté par le père et indique que le shell est bloqué jusqu'à ce que le fils soit mort.

Utilisation de google(copilot) pour le code 
Q.3 Le but dans cette question est d'ajouter 2 fonctions. La 1er va permettre de reconnaitre le exit et la 2e va permettre de dire au revoir et de sortir du programme.

_strncmp(a, b, n)_ compare deux chaînes caractère par caractère, au plus n caractères, et
renvoie 0 si elles sont identiques. La fonction renvoie donc 1 (vrai) quand la commande
est exit, 0 (faux) sinon 

Cette comparaison s'arrête dès la 1er différence qu'il rencontre entre les 2 chaines.

Q.4 Le but ici va être de récupérer la façon a fini et pour cela le main garde cette information et on y a accès ensuite  grâce au prompt. On va construire un prompt un peu plus élaboré.
 Si status == no_status (avant la toute première commande), on affiche seulement
enseash % 
Sinon on affiche enseash + [exit: ou [sign: + le nombre + ] + % .


 execute_command renvoie le statut du fils. Il y a 2 différences avec la question 3 dans cette partie. wait(NULL) devient wait(&status), c'est à dire que l' on donne l'adresse de la variable status, et wait.

 La fonction devient static int et finit par return status; : le main récupère l'enveloppe.
écrit dedans comment le fils s'est terminé.

Utilisation de google(copilot) pour le code





