RaidFlow 2.0.84

Les overlays des timers et des GvG utilisent maintenant une même feuille de style pour leurs contours à 10 px, leur fond, leurs bordures et leur en-tête. Suppression de l’ancien découpage natif Windows des timers qui arrondissait les coins à 16 px. Réglages d’opacité conservés.

Les vocaux GvG créés par RaidFlow sont supprimés automatiquement 30 minutes après le début de leur événement, au prochain passage du bot. La file est persistante, reprend aussi les vocaux déjà créés et reste indépendante du masquage de l’overlay et du retrait des annonces à +7 minutes. Les vocaux ordinaires et le salon d’attente ne sont pas concernés. Vérification du serveur et du type vocal avant suppression, traitement idempotent des salons déjà retirés, reprise avec délai en cas de permissions insuffisantes ou de limitation Discord. Le bot doit pouvoir gérer les salons. Les erreurs de suppression et de déplacement sont visibles dans la carte GvG.

Validation : 125 tests serveur et 125 tests du Worker compilé, contrôles des overlays et de l’horloge, vérification visuelle des styles identiques (rayon 10 px, contour et fond identiques), intégrité complète de l’installeur et de l’ASAR. API Discord simulée : pas de suppression de salon réel pendant les tests.
