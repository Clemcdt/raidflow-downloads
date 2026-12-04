RaidFlow 2.1.64 — choix de confidentialité et revue du rapport utilisateur

La capture locale utilisée pour masquer les overlays et le lancement avec ROB RUN sont désactivés par défaut, y compris après migration des réglages précédents. Chacun dispose d’une case distincte avec explication. Désactiver la capture arrête son auxiliaire ; désactiver le suivi retire le raccourci de démarrage Windows. Le nouveau raccourci vérifie le script de suivi avant exécution.

La connexion Discord passe désormais par le navigateur habituel puis une autorisation explicite de l’appareil. L’annuaire est masqué par défaut ; chaque joueur peut choisir de rendre son profil visible. Les interrogations périodiques de compte/clan/social sont limitées en l’absence de connexion. Les réglages de mise à jour manuelle de 2.1.63 restent en place, avec un accès aux notes de version.

CollectionWatcher.exe reste retiré. Les auxiliaires inutilisés GameVisibility.exe et NativeGlass.exe sont également retirés de la distribution et nettoyés uniquement dans le dossier RaidFlow. Les timers et données personnelles ne sont pas supprimés.

Politiques revues : capture locale, identité et permissions Discord, accès technique de l’exploitant, traductions et prestataires, conservation et suppression sur demande, absence de chiffrement de bout en bout et limites des signatures. Aucun certificat Authenticode ou accord officiel ROB RUN n’est revendiqué. La revue détaillée est disponible dans AUDIT-2.1.64.md ; les durées des logs et garanties contractuelles de transfert restent à documenter.

Validation : 175 tests web et suites PC hors réseau, contrôle Ed25519/SHA-256, comparaison complète avec l’installateur 2.1.63 ; vérifications Windows obligatoires avant publication. Une ancienne version doit être volontairement mise à jour pour bénéficier des nouveaux choix.
