Correction des boutons de timers coupés dans la barre : la largeur de chaque timer suit désormais son nom, son compteur et ses commandes, sans largeur fixe inutile. Le nom complet est disponible dans une infobulle si son affichage est plafonné.

La largeur automatique de la barre utilise les mesures réelles des modules et timers. Une ancienne largeur fixe trop étroite est compensée pour conserver au moins un timer entier, dans les limites de l’écran ; les autres restent accessibles par défilement horizontal. La hauteur compacte de 40 px, les coins arrondis, le déplacement, la position sauvegardée et l’affichage en capture sont conservés.

Validation : 160 tests applicatifs hors ligne et 15 fichiers de tests du client ; mesure des largeurs, limite native, contrôle visuel du cas fourni, pause/reprise et noms courts/longs avec API native simulée. Contrôles Windows de l’installateur et du cycle de vie.
