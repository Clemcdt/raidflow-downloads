RaidFlow 2.0.83 — Vocaux GvG et ouverture Discord

Déplacement automatique des participants inscrits déjà connectés en vocal sur le serveur de la GvG, dès que son salon est prêt (10 minutes avant le début). Une seule fois par personne. Les remplaçants ne sont déplacés que s’ils obtiennent une place de participant. Les joueurs hors vocal ne sont pas connectés par le bot.

Salon d’attente configurable dans les réglages Discord du clan. Activation par événement ; pour les GvG existantes, utiliser Activer le déplacement auto. Fin des déplacements à l’annulation ou sept minutes après le début.

Le bot doit disposer de Voir le salon, Se connecter et Déplacer des membres dans les vocaux concernés. Reprises automatiques limitées et erreurs affichées en cas de permissions insuffisantes ou de limitation Discord. Aucun nouveau processus auxiliaire.

Le bouton Rejoindre le vocal de l’overlay privilégie le protocole de l’application Discord ; navigateur en secours si aucun gestionnaire n’est disponible ou si son ouverture échoue.

Validation : 118 tests serveur source et 118 tests du Worker compilé ; contrôles du lien Discord, de l’identité clan, de l’overlay GvG et du chargement ; intégrité de l’installeur et correspondance ASAR/source. Contrôles Discord simulés, aucun déplacement réel de membre pendant les tests.
