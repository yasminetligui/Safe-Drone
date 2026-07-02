
Chacun d’entre nous à eu un nombre d’issues différent à implémenter en fonction de leur difficulté établie dans le TP2. 

Commentaire Mark :
Dans ce projet, j'ai pris en charge les issues 35, 44 et 43, en les résolvant conformément aux exigences spécifiées. En outre, j'ai développé un test unitaire pour la fonction calculate_rpm_deviation, qui vérifie le comportement de la fonction lorsque la déviation des RPM dépasse ou ne dépasse pas un seuil de 20%. Ce test garantit que la fonction répond correctement aux variations des RPM calculés par rapport aux RPM réels, assurant ainsi la fiabilité du système de contrôle du moteur.

Commentaire Laetitia :
Dans ce projet, j'ai pris en charge et résolu les issues 46, 45, 50, 41, et 29, en veillant à répondre aux exigences spécifiées pour chaque issue. De plus, j'ai développé un test d'intégration pour la fonction SwitchOn, qui vérifie le comportement de la fonction lors du passage entre les différents modes de fonctionnement (STO, degraded, et running). Ce test garantit que la fonction configure correctement les paramètres de sécurité et d'activation en fonction du mode cible, assurant ainsi la robustesse et la sécurité du système de contrôle du moteur.

Commentaire Yasmine :
Dans ce projet, j'ai pris en charge et résolu les issues 25, 28, et 33. De plus, j'ai développé un test unitaire pour la fonction CheckTemp100, qui gère les différents scénario de dépassement ou non de température. 

Commentaire Rayane :
Dans ce projet, j'ai pris en charge et résolu les issues 42, 32, 48, 37 et 31. De plus, j'ai développé un test unitaire pour la fonction Checktemp, qui vérifie si sur chaque lapse de temps de 200ms, que la RPM n’a pas chuté brutalement. 

Commentaire Martin :
Dans le projet j'ai codé les tasks #40 36 30 et 26. Il à d'abord fallu établir les bases de l'architecture du code pour mieux se coordonner. Malgré tout, une erreur que nous avons sûrement faite est de s'être reparti les tâches selon leur difficulté et non leurs liens ce qui nous à amener à développer des fonctions pour des issues différentes. J'ai donc du faire de nombreux réajustements lors des merges finaux.
 

Commentaire Zaynab :

Dans ce projet, j'ai pris en charge et résolu les issues 49, 54, et 47. De plus, j'ai développé un test d’intégration qui vérifie que le changement de mode est bien géré lorsque la température dépasse le seuil des 100 degrès J’ai également réaliser et expliqué le test système


Test Unitaire 1 : rpm_deviation_test.cpp
Le test intitulé "DeviationExceedsThreshold" vérifie si la fonction calculate_rpm_deviation retourne true lorsque la déviation entre les RPM calculés et réels dépasse le seuil de 20%. Dans ce test, les valeurs fournies sont calculated_rpm = 1000.0 et actual_rpm = 800.0. La déviation calculée est de 200 RPM, ce qui correspond à une déviation de 25% par rapport à actual_rpm. Étant donné que cette déviation dépasse le seuil de 20%, le test s'attend à ce que la fonction retourne true, ce qui confirme que la déviation est correctement détectée comme excessive.
Le test "DeviationDoesNotExceedThreshold" évalue le comportement de la fonction calculate_rpm_deviation lorsque la déviation entre les RPM calculés et réels ne dépasse pas le seuil de 20%. Dans ce cas, les valeurs fournies sont calculated_rpm = 1000.0 et actual_rpm = 950.0. La déviation est de 50 RPM, soit une déviation de 5% par rapport à actual_rpm, bien en dessous du seuil de 20%. Par conséquent, le test s'attend à ce que la fonction retourne false, indiquant que la déviation n'est pas suffisamment grande pour être considérée comme excessive.


Test Unitaire 2 : test_check_temp_100.cpp
La fonction CheckTemp100 du fichier student_code.c a pour objectif de vérifier si une température a atteint ou dépassé les 100 degrés. En vue des issues boards, le drone doit après 100 ms de température critique ( >=100), passer en mode STO (ce passage est fait dans une boucle if du main). De ce fait, dès qu'une température anormale est détectée, mais la fonction retourne toujours false car nous n’avons pas encore besoin d’appeler le mode STO. On lance également un timer qui est itéré à chaque appel pour compter les 100ms. Lorsque l’on atteint les 100ms, la fonction STO est appelée dans le main (car la fonction retourne à présent true) et donc il ne sert plus a rien de continuer d’itérer le timer dans notre fonction, c’est pourquoi nous le remettons à 0. Voici les tests Google Test réalisés pour vérifier tout cela:
Test pour les températures inférieures à 100 (TempBelow100) : Ce test vérifie que, pour des températures inférieures à 100 degrés (50.0, 75.0, 99.9), la fonction retourne toujours false et réinitialise le timer à 0.
Test pour des appels successifs avec des températures inférieures à 100 (TempBelow100Repeated) : Ce test effectue dix appels successifs à la fonction avec une température de 99.9 degrés pour s'assurer que le timer reste à 0 et que la fonction retourne false à chaque appel.
Test pour la température exactement à 100 (TempExactly100) : Ce test simule 100000 appels de la fonction avec une température de 100 degrés. On vérifie donc, comme souhaité dans notre fonction, si elle retourne false pour les 99999 premiers appels à une température de 100 degrés et true au 100000ème appel, indiquant que la température a été maintenue à 100 degrés pendant 100 ms et que le timer est bien réinitialisé à 0 après le 100000ème appel (mode STO appelé dans le main donc compteur à présent inutile).
Test pour les températures supérieures à 100 (TempAbove100) : Ce test vérifie le comportement de la fonction pour une température de 101 degrés. La fonction est appelée 100000 fois avec cette température. Elle doit retourner false pour les 99999 premiers appels et true au 100000ème, confirmant que la température a été maintenue au-dessus de 100 degrés pendant 100 ms. Le timer doit également être réinitialisé à 0 après le 100000ème appel.
Test pour réinitialiser le timer lorsque la température baisse (ResetTimerOnTempDrop) : Ce test commence avec un timer initialisé à 50000 et une température de 101 degrés pour incrémenter le timer. Ensuite, la température est abaissée à 99.9 degrés pour vérifier que le timer est réinitialisé à 0, et que la fonction retourne à présent à false.
Ces tests unitaires assurent une couverture complète des cas d'utilisation de la fonction CheckTemp100. Ils valident que la fonction se comporte correctement pour des températures inférieures, égales et supérieures à 100 degrés, et que le timer est correctement réinitialisé lorsque la température redescend en dessous de 100 degrés ou que la température est maintenue à plus de 100 degrés pendant 100ms. Ces tests garantissent la robustesse et la fiabilité de la fonction dans divers scénarios, contribuant ainsi à la qualité globale du code.


Test Unitaire 3 : rpm_decrease_test.cpp
La fonction Checkrpmdecrease a pour objectif de vérifier si entre 200ms, la RPM n’a pas chuté brutalement de 50%. Initialement, la fonction que nous avons rendu dans le TP03 dans le fichier student_code.c n’a pas passé les tests que nous avons réalisé dans le cadre du TP04, car non seulement la variable old_rpm n’était pas un pointeur et donc elle ne se mettait à jour que le temps de l’appel de la fonction, mais aussi les tests nous ont permis de nous rendre compte que le old_rpm n’était mis à jour que dans la boucle if de notre fonction, c’est à dire seulement si un changement brutal de RPM après 200ms est détecté, et non pas toutes les 200ms comme voulu, ce qui était une erreur d’inattention de notre part. Nous avons alors effectué les changements nécessaires de la fonction dans le fichier rpm_decrease_test.c et non dans le fichier student_code.c pour ne pas toucher au rendu de notre TP03. Voici les test qui nous ont été utiles pour détecter nos erreurs : 
Test pour vérifier si la diminution de 50% de la RPM est détectée toutes les 2000000 unités de temps, donc chaque 200ms (RpmDecreaseDetected) :
Scénario : Les valeurs de new_rpm testées sont 30.0, 40.0, et 49.9, donc pour une baisse de plus de 50% de la RPM car le old_rpm a été initialisé à 100.
Résultat Attendu : La fonction doit retourner true pour chaque valeur de new_rpm et mettre à jour old_rpm à la nouvelle valeur de new_rpm : test réussi.
Test pour vérifier si la diminution de RPM n'est pas détectée si t_timer n'est pas multiple de 2000000 (RpmDecreaseNotDetectedDueToTimer) :
Scénario : Les valeurs de t_timer testées sont 1999999, 2000001, et 3000000, avec new_rpm de 30.0, 40.0, et 49.9 (baisse de plus de 50%).
Résultat Attendu : La fonction doit retourner false pour chaque combinaison de t_timer et new_rpm. Si t_timer n'est pas un multiple de 2000000, old_rpm ne doit pas être mis à jour : test réussi.
Test pour vérifier si la diminution de RPM n'est pas détectée si la nouvelle RPM n'est pas inférieure à 50% de l'ancienne RPM lorsque nous avons atteint à nouveau 200ms (RpmDecreaseNotDetectedDueToRpm) :
Scénario : Les valeurs de new_rpm testées sont 50.0, 60.0, et 100.0, avec t_timer fixé à 2000000.
Résultat Attendu : La fonction doit retourner false pour chaque valeur de new_rpm, mais old_rpm doit être mis à jour à chaque itération : test réussi.
Test pour vérifier la réinitialisation de old_rpm chaque 200ms avec plusieurs valeurs de new_rpm (OldRpmMultipleValues) :
Scénario : Les valeurs de new_rpm testées sont 30.0, 40.0, 45.0, 55.0, 60.0, et 70.0, avec t_timer fixé à 2000000.
Résultat Attendu : La fonction doit retourner true pour indiquer que le timer est bien un multiple de 200ms, et old_rpm doit être mis à jour à chaque itération : test réussi.


Test d’Intégration 1: switch_on_test.cpp

Le test "TestSwitchToSTOMode" vérifie si la fonction SwitchOn configure correctement le mode STO (Safe Torque Off). Les paramètres initiaux sont sto_active_low = true, enable = true, et target_mode = 0 (indiquant le mode STO). Après l'appel de la fonction SwitchOn, le test vérifie que le mode retourné est bien 0 (STO mode), que sto_active_low est false, et que enable est également false, confirmant que le système a bien basculé en mode STO.

Le test "TestSwitchToDegradedMode" vérifie si la fonction SwitchOn configure correctement le mode dégradé. Les paramètres initiaux sont sto_active_low = true, enable = true, et target_mode = 1 (indiquant le mode dégradé). Après l'appel de la fonction SwitchOn, le test vérifie que le mode retourné est 1 (degraded mode), que sto_active_low est true, et que enable est également true, indiquant que le système a bien basculé en mode dégradé.

Le test "TestSwitchToRunningMode" vérifie si la fonction SwitchOn configure correctement le mode de fonctionnement normal. Les paramètres initiaux sont sto_active_low = true, enable = true, et target_mode = 2 (indiquant le mode de fonctionnement normal). Après l'appel de la fonction SwitchOn, le test vérifie que le mode retourné est 2 (running mode), que sto_active_low est true, et que enable est également true, confirmant que le système a bien basculé en mode de fonctionnement normal.


Test d’Intégration 2: switch_on_check_temp_test.cpp

Le test d’integration permet de vérifier qu’on passe au mode souhaité lorsqu’une anomalie de température a été détectée. Nous avons choisi de réaliser ce test d’intégration pour une fonction que nous testons dans le test unitaire 2. Ainsi on est certains que nous testons bien l’intégration et que la fonction appelée est déjà correcte.
Les tests TestTempMode gèrent le changement de mode en fonction de la température. La fonction utilise CheckTemp100_2 (dont le fonctionnement est détaillé ci-dessus), mettant à jour un compteur de temps (temp2_timer). Si ce seuil est dépassé, SwitchOn_2 change le mode du système en mode DEGRADED. Le premier test (TempExceedsThreshold) confirme que le système passe en mode DEGRADED lorsque la température est élevée (120°C), tandis que le second test (TempDoesNotExceedThreshold) vérifie que le système reste en mode RUNNING lorsque la température est normale.




Test Système :

Nous allons implémenter un test système pour vérifier le bon fonctionnement de notre moteur. Pour cela, nous vérifierons que le système se trouve dans le mode désiré pour toutes les situations critiques qu’il rencontre. À chaque fois, nous rappellerons la fonction ‘run_trapezoidal_controller’ en fixant les arguments désirés. Pour ce faire, il est nécessaire de créer une instance dédiée aux tests afin de ne pas influencer les caractéristiques utilisées par notre moteur en production. La ControllerIo contient toutes les valeurs utilisées dans la simulation. Nous allons donc créer un ControllerIo dédié aux tests, que nous appellerons IOTEST.

Passage en STO mode :

- if no reaction is measured on the actual RPM for more than 200ms after a change on target RPM : 
On fixe IOTEST.motor_quant.target_rpm à une valeure et IOTEST.motor_quant.actual_rpm et on les garde constantes. Au bout de 200 ms (grâce aux sim.duration de IOTEST), on vérifie si le système passe en mode STO, si c’est le cas, ce test passe.

- after spending 2000ms in DEGRADED_Mode:
On met le système en mode DEGRADED en choisissant des paramètres de IOTEST qui le forcent dans ce mode, et on vérifie bien qu’il le soit avant de débuter le test.
On appelle la fonction en retenant les durée de simulation puis on vérifie qu’après 2s le mode est passé en STO mode.

- if the temperature value is measured above 145°C for more than 100ms:
On fixe IOTEST.motor_quant.temp à une valeure supérieure à 145 et on la maintient pendant au moins 100ms. Puis on vérifie si le système passe en mode STO, si c’est le cas, ce test passe.

- if Start/Stop input changes to low but the RPM doesn't decrease of at least 50% in 2000ms:
On fixe l’entrée Start/Stop à 0 puis on fixe IOTEST.motor_quant.target_rpm à une certaine valeur et IOTEST.motor_quant.actual_rpm à 50% de cette valeur et on verifie que après 2s que le système passe en STO Mode.


- if "Calculated_RPM" and actual RPM have a deviation of more than 10% :
On fixe de la même manière une valeur actual_rpm et des valeurs des capteurs Hall (qui gènèreront une calculated RPM) avec un écart >10%. Puis on vérifie que le moteur passe en STO_MODE.

- if oscillation of more than 5% is measured on Torque input for more than 1ms:
On définit une valeur de référence pour l’entrée de couple, puis on crée une oscillation de plus de 5% autour de cette valeur, pendant une durée de plus de 1 ms. Après cette période d'oscillation, on vérifie si le système est passé en mode STO. Si le mode STO est activé, le test est réussi.

Passage en RUNNING mode :

- it is in DEGRADED_Mode and the temperature is measured below 90°C during 200ms:
On met le système en mode DEGRADED (en fixant les paramètres qui le force à cet état et vérifier l’état avec un test intermédiaire), puis on fixe la température à une valeur inférieure à 90°C et on la maintient pendant 200ms. On vérifie que le système passe en mode RUNNING.


Passage en DEGRADED mode :

- if the temperature value is measured above 100°C for more than 100ms
On fixe IOTEST.motor_quant.temp à une valeur supérieure à 100°C et on la maintient pendant au moins 100ms. On vérifie que le système passe en mode DEGRADED.

Ce test va également nous permettre de vérifier un autre critère par la suite sans réinitialisation : 
    - When the system is in DEGRADED_Mode, the target RPM shall be limited to 4000 rpm : 
    On vérifie que IOTEST.motor_quant.target_rpm est limité à 4000 rpm.

- Check que les tests produisent les bons messages d’erreur dans l’ordre de test : 
À l’issue de chacun des tests décrits ci-dessus, on ouvre le fichier log qui inscrit les changements de mode et on vérifie que ceux-ci correspondent bien à ce qui est attendu.

