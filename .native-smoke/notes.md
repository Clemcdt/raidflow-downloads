RaidFlow 3.0.0 utilise une interface Windows native : fenêtre principale, timers, alertes, overlay et suivi des menus dans un seul processus RaidFlow, sans Electron, WebView, PowerShell ou assistant Menus séparé.

Les fonctions de préparation, GvG, collections et outils utilisent les données existantes. La connexion Discord passe par le navigateur, puis les échanges et la synchronisation sont effectués par le programme natif.

Installation : quitter l’ancienne application via Quitter, installer la 3.0.0, puis Réglages → Connecter Discord → Récupérer ma sauvegarde. L’ancien profil reste conservé. Les installations 2.x gardent leur canal compatible vers 2.0.74 ; le passage au moteur natif nécessite cet installateur.

Validation : compilation Windows, onze écrans et overlay vérifiés sur Windows, tests du cœur natif et du service. Le fonctionnement en situation réelle dans ROB RUN reste à vérifier sur le PC de l’utilisateur. Sources de développement privées.
