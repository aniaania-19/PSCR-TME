## Machine de mesure

Collez ici le bloc produit par `./machine-info.sh`, puis complétez le contexte de mesure.

## Machine de mesure

```text
Date : 2026-11-29 11:13 UTC
Système : Linux 7.1.5+kali-amd64 x86_64
Distribution : Kali GNU/Linux Rolling
CPU logiques (système) : 8
CPU : 11th Gen Intel(R) Core(TM) i5-1135G7 @ 2.40GHz
Threads par cœur : 2
Cœurs par socket : 4
Sockets : 1
Fréquence maximale annoncée (MHz) : 4200.0000
CPU logiques disponibles pour ce processus : 8
RAM visible : 7.4 GiB
Compilateur par défaut : c++ (Debian 16.2.0-3) 16.2.0
```
Debug/Releas:
native ( dual boot)



## Question 1

```text

```

## Question 2

```text
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt freqstd   
Preparing to parse ../WarAndPeace.txt (mode=freqstd N=4), containing 3235342 bytes
Total runtime (wall clock) : 194 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_naive 4
Preparing to parse ../WarAndPeace.txt (mode=mt_naive N=4), containing 3235342 bytes
double free or corruption (out)
zsh: abort      ./countword ../WarAndPeace.txt mt_naive 4
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_naive.freq   
Files freqstd.freq and mt_naive.freq differ
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_naive 4
Preparing to parse ../WarAndPeace.txt (mode=mt_naive N=4), containing 3235342 bytes
Total runtime (wall clock) : 74 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt freqstd   
Preparing to parse ../WarAndPeace.txt (mode=freqstd N=4), containing 3235342 bytes
Total runtime (wall clock) : 183 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_naive.freq   
Files freqstd.freq and mt_naive.freq differ
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ 



```

## Question 3

```text

atomic resout le probleme du fait que l'operation total_words++; soit faite a un meme moment entre deux thread, qu'il y'ai donc un data race entre eux
 mais il y'a un probleme non résolu et c'est  la map um , qui elle est sans protection, d'ou les resultats faux
 um[word] se deompose en plusieurs opérations: lecture, ajout et reecriture , il se peut que deux threads effectuent l'addition par exemple l'un apres l'autre et l'ecriture l'un apres l'autre
 
 traces:
 atomic resout le probleme du fait que l'operation total_words++; soit faite a un meme moment entre deux thread, qu'il y'ai donc un data race entre eux
 mais il y'a un probleme non résolu et c'est  la map um , qui elle est sans protection, d'ou les resultats faux
 um[word] se deompose en plusieurs opérations: lecture, ajout et reecriture , il se peut que deux threads effectuent l'addition par exemple l'un apres l'autre et l'ecriture l'un apres l'autre
 
        
```

## Question 4
 
```text
la section critique englobe la manipulation des variables partagées , a savoir la map ainsi que total_word , il me semble que dans ce cas un mutex commun est adéquat car les deux variables sont manipulé par la meme fonction et au meme endroit

dans un code ou les manipulations ne sont pas au meme moment ,il faut cibler ou est ce qu'il faut poser les sections critiques , la bonne pratique étant de les garder ( les sections critiques) les plus petites possible.
                                                                                               
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_mutex 4
Preparing to parse ../WarAndPeace.txt (mode=mt_mutex N=4), containing 3235342 bytes
Total runtime (wall clock) : 148 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_mutex.freq   
All files are identical

```

## Question 5

```text

cette solution evite des synchronisations car il n'y a plus de variables partagées
et c'est bien plus rapide que la solution avec des mutex , car ça evite les blocages

┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_hashes 4
Preparing to parse ../WarAndPeace.txt (mode=mt_hashes N=4), containing 3235342 bytes
Total runtime (wall clock) : 85 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_hashes.freq             
All files are identical
```

## Question 6

```text
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_hnaive 4
Preparing to parse ../WarAndPeace.txt (mode=mt_hnaive N=4), containing 3235342 bytes
Total runtime (wall clock) : 74 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_hnaive.freq   
Files freqstd.freq and mt_hnaive.freq differ

```

## Question 7

```text
non car atomique ne protege que la valeur et pas la structure de la table , les data races sont alros ttoujours d'actualité

┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_atomic.freq 
Files freqstd.freq and mt_atomic.freq differ
                                              
```

## Question 8

```text
──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_hmutex 1
Preparing to parse ../WarAndPeace.txt (mode=mt_hmutex N=1), containing 3235342 bytes
Total runtime (wall clock) : 192 ms
                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt freq       
Preparing to parse ../WarAndPeace.txt (mode=freq N=4), containing 3235342 bytes
Total runtime (wall clock) : 189 ms


avec un seul thread hmutex et freq sont tres proches en terme de temps , car il n'y a pas de race  on deduit alors que le cout d'un verrou ( lock et unlock ) est faible ,et ce qui rallonge le temps d'execution c'est la contention

```

## Question 9

```text

Oui ça fonctionne
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ./countword ../WarAndPeace.txt mt_hfine 1
Preparing to parse ../WarAndPeace.txt (mode=mt_hfine N=1), containing 3235342 bytes
Total runtime (wall clock) : 188 ms
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME3/build-release]
└─$ ../check.sh freqstd.freq mt_hfine.freq   
All files are identical

```

## Question 10

```text
Trace à compléter.
```

## Question 11

```text
Trace à compléter.
```
