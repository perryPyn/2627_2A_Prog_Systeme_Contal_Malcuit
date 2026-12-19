# Ensea in the Shell (`enseash`)

L'objectif est de réaliser un micro shell en C capable d'exécuter des commandes, d'afficher leur code de retour et leur temps d'exécution, ainsi que de gérer les arguments et les redirections.

## 1. Message d'accueil et prompt simple (`1.c`)

On commence par afficher le message du shell ainsi que l'usage directement sur la sortie standard avec `write` (sans passer par `printf`) :

```1.c
while (1) {
  // Mesage du shell
  write(STDOUT_FILENO, MSG_SHELL, strlen(MSG_SHELL));
  write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
  return EXIT_SUCCESS;
}
```

La boucle se termine immédiatement après ce premier affichage pour valider le fonctionnement de base.

## 2. Exécution d'une commande simple (`2.c`)

On met en place la boucle REPL en lisant la commande sur `STDIN_FILENO` avec `read`. On crée ensuite deux fonctions utilitaires (`write_msg` et `read_comp`) pour simplifier l'affichage et la comparaison de chaînes avec `strncmp`.

Pour exécuter `date`, on passe par un `fork()` suivi de `execl` dans le processus fils tandis que le père attend la fin de l'exécution :

```2.c
if (read_comp("date\n") == 0) {
  int status;
  pid_t pid = fork();
  if (pid != 0) {
    wait(&status);
  } else {
    execl("/usr/bin/date", "/usr/bin/date", (char *)NULL);
    exit(EXIT_FAILURE);
  }
}
```

## 3. Gestion de la sortie et commandes génériques (`3.c`)

On ajoute la commande `exit\n` qui affiche `Bye bye...` et quitte proprement le shell. Pour ne plus se limiter à `date`, on écrit une fonction `exec_prog()` qui concatène `/usr/bin/` avec le contenu du buffer et retire le `\n` final :

```3.c
char path[128] = DEFAULT_BIN_PATH;
strcat(path, buf);
path[strlen(path) - 1] = '\0'; // On enlève le '\n'
```

## 4. Affichage du code de retour (`4.c`)

On récupère le statut de terminaison du processus fils via la variable globale `status` et la macro `WIFEXITED(status)` :

```4.c
if (WIFEXITED(status)) {
  char status_c[16], exit_msg[BUFSIZE] = MSG_TERM_CODE;

  sprintf(status_c, "%d", WEXITSTATUS(status));
  strcat(exit_msg, status_c);
  strcat(exit_msg, "\n");

  write_msg(exit_msg);
}
```

On obtient bien le code de sortie après chaque commande. En revanche, les arrêts par signal (`WIFSIGNALED`) ne sont pas encore affichés.

## 5. Mesure du temps d'exécution (`5.c`)

Pour mesurer la durée d'exécution, on utilise `clock_gettime` avec `CLOCK_REALTIME` au travers d'une fonction `get_time` :

```5.c
time_t start, finish;

get_time(&start);
exec_prog();
get_time(&finish);
```

La différence est convertie en millisecondes et ajoutée au message de retour (`(finish - start) / 1000000`).

Un point d'attention : `get_time` ne stocke que `ts.tv_nsec` (sans `ts.tv_sec`), ce qui fonctionne pour des commandes courtes sur la même seconde mais peut fausser le résultat si la commande chevauche deux secondes. Il faudrait alors prendre en compte `ts.tv_sec`.

## 6. Commandes complexes avec arguments (`6.c`)

On découpe la chaîne entrée par l'utilisateur grâce à `strtok` dans `extract_args`, en terminant le tableau par `NULL` pour que `execvp` sache où s'arrêter :

```6.c
int exec_prog(char *args[BUFSIZE]) {
  int status;
  pid_t pid = fork();
  if (pid != 0) {
    wait(&status);
  } else {
    execvp(args[0], args); // execvp permet de chercher de lui même dans $PATH
    exit(EXIT_FAILURE);
  }

  return status;
}
```

Le passage de `execl` à `execvp` permet aussi de ne plus coder `/usr/bin/` en dur et de chercher directement dans `$PATH`. On en profite pour passer `buf` en variable locale afin de le réinitialiser à chaque tour de boucle.

## 7. Redirection vers un fichier (`7.c`)

On gère la redirection de sortie `>` en détectant sa présence avec `strchr(buf, '>')`. On sépare ensuite la commande du nom de fichier avec `extract_args`.

Pour récupérer la sortie du programme, on crée un tube (`pipe`) et on redirige `STDOUT_FILENO` du fils vers son entrée avec `dup2` :

```7.c
if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
  close(pipe_fd[1]);
  exit(EXIT_FAILURE);
}
close(pipe_fd[1]);

execvp(args[0], args);
```

Le père lit le résultat dans un buffer de 4096 octets puis l'écrit dans le fichier cible via `write_file`. Il faudra faire attention car le fichier cible sera ici écrasé. Il faudrait vérifier d'abord s'il exite et demander la confirmation de l'utilisateur.

Par manque de temps, la redirection d'entrée `<` ainsi que les questions 8 (pipes entre commandes) et 9 (processus en arrière-plan avec `&`) n'ont pas encore été implémentées.
