## Question 1

```                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ rm -rf output_reference
                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ time ./build/TME4 -m resize -i  input_images -o output_reference
Image resizer starting with input folder 'input_images', output folder 'output_reference', mode 'resize', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 140642432514688 (main): 3465 ms CPU
Total runtime (wall clock): 3698 ms
Memory usage: Resident: 53.2 MB, Peak: 136 MB
Peak RSS (bytes): 143036416
Total CPU time across all threads: 3465 ms

real    3.71s
user    4.15s
sys     0.24s
cpu     118%
                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ rm -rf output_images                                            
                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ ./build/TME4 -m pipe -i input_images -o output_images     
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 139922402965184 (treatImage): 3446 ms CPU
Thread 139922447256192 (main): 2 ms CPU
Total runtime (wall clock): 3694 ms
Memory usage: Resident: 53.3 MB, Peak: 137 MB
Peak RSS (bytes): 143212544
Total CPU time across all threads: 3448 ms
                                                                                                                   
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ time ./build/TME4 -m pipe -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 140681173530304 (treatImage): 3396 ms CPU
Thread 140681217784448 (main): 2 ms CPU
Total runtime (wall clock): 3639 ms
Memory usage: Resident: 53.3 MB, Peak: 137 MB
Peak RSS (bytes): 143278080
Total CPU time across all threads: 3398 ms

real    3.65s
user    4.16s
sys     0.19s
cpu     119%

┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ ./check.sh output_reference output_images            
OK : 41 fichiers dans chaque dossier.
...
```

## Question 2

```e
en inversant 2 et 3:
ça bloque car la capacité de la file est de 1 et on essaye d'inserer 2 imagine sans qu'il n'y ai jamais de consommateur pour consommer la premiere afin de rendre l'insertion de la deuxieme possible
trace:
──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ timeout 10 ./build/TME4 -m pipe -q 1 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1

┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ echo $?
124

en inversant 3 et 4:
on  envoie un signal de terminaison a un consomateur il le prend en compte et se termine et quand on essaye d'inserer des chemins dans la file , le premier sera inseré normalement et le deuxieme bloque , car la capacité de la file est atteinte et il n'y a plus de consomateur donc l'opp bloquée est findImageFiles
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ ./build/TME4 -m pipe -q 1 -i input_images -o output_images 
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 140438608541376 (treatImage): 0 ms CPU
^C
     
     
en inversant 4 et 5
donc le consommateur attend a qu'on inserer encore ds chemins car il ne recoit jamias de signal d'arrete , ce qui est bloquant est l join car le consomateur attend indefiniment donc on se bloque indefiniment sur le join, ce quii bloque donc c'est worker.join

┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ timeout 10 ./build/TME4 -m pipe -q 1 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ echo $?
124

```

## Question 3

```oui la version en multi thread a effectivement été plus rapide
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ timeout 10 ./build/TME4 -m pipe_mt -q 1 -n 1 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe_mt', nthreads 1, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 139805023270592 (treatImage): 3376 ms CPU
Mode pipe_mt a implementer (Q3).
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ rm -rf output_images                                                         
                                                                                                                    
┌──(ania㉿kali)-[~/PSCR-TME/TME4]
└─$ timeout 10 ./build/TME4 -m pipe_mt -q 1 -n 4 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe_mt', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 140360984557248 (treatImage): 1008 ms CPU
                                                                                                                    
...
```

## Question 4

```text
...
```

## Question 5

```text
...
```

## Question 6

```text
...
```

## Question 7

```text
...
```

## Question 8

```text
...
```

## Question 9

```text
...
```
