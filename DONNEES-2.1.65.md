# RaidFlow 2.1.65 — suppression du compte et conservation

## Choix du joueur

Paramètres → Supprimer mon compte. Le serveur prépare une confirmation liée à la session et valable dix minutes. Le joueur doit écrire `SUPPRIMER`. Aucun identifiant de compte choisi par le client n’est utilisé pour sélectionner le compte à supprimer : seul le compte authentifié est concerné.

Une fois accepté, l’accès est révoqué sur tous les appareils. Un reçu secret, conservé dans la session du navigateur, permet de suivre le nettoyage sans conserver la connexion au compte. Le serveur n’en stocke que l’empreinte. Le nettoyage est repris par lots en cas de fermeture du logiciel ou de panne. Deux passages, avec un délai de deux minutes avant le second, limitent les résidus de requêtes déjà en cours.

Le nettoyage retire le profil, les sauvegardes actuelles et anciennes liées au même compte, les sessions, autorisations d’appareil, identités, codes amis, abonnements push et références sociales. Les groupes dirigés sont fermés, les partages personnels et affectations sont retirés. Les groupes/clans des autres membres et leurs données sont préservés. Le chef d’un clan partagé doit transférer la direction avant la suppression ; un clan qui ne contient plus que lui est supprimé avec sa configuration.

Le joueur peut effacer aussi les timers et sauvegardes locales de l’appareil utilisé. Les copies locales des autres appareils, fichiers de configuration Windows, compte Discord, rôles et publications déjà envoyées sur Discord restent distincts : ils ne sont pas effacés à distance par ce bouton.

Une trace minimale de révocation est conservée au maximum 31 jours après la fin du nettoyage, puis purgée : identifiant du compte, dates et compteurs techniques, sans pseudo, avatar ou sauvegarde. Une nouvelle connexion volontaire peut créer un nouveau profil après nettoyage ; les anciennes sessions et sauvegardes ne sont pas restaurées.

## Politique choisie par le propriétaire

- Comptes et données personnelles : purge après **12 mois sans utilisation** du service connecté. Les actions signées d’inscription Discord comptent aussi comme activité d’un profil existant.
- Anciens comptes sans date fiable : initialisation de l’activité à la mise en place du suivi, sans inventer une inactivité historique.
- Chef d’un clan partagé inactif : purge des sauvegardes personnelles et notifications ; conservation de l’identité et de la responsabilité indispensables à la direction jusqu’au transfert ou à une résolution avec l’exploitant. Les autres membres ne perdent pas leur clan.
- Sessions et autorisations temporaires : suppression après expiration.
- Limitation de fréquence des connexions : 24 heures.
- Références techniques aux interactions Discord : 7 jours.
- Équipes temporaires : 30 jours sans mise à jour.
- Révocation de compte terminée : 31 jours maximum.

## Entretien automatique

Les outils MCP du Site sont réservés au propriétaire vérifié par la plateforme ; l’adresse vérifiée doit correspondre à `RAIDFLOW_MAINTENANCE_OWNER`, configurée dans l’environnement serveur. Aucun secret de maintenance n’est mis dans la page, le dépôt public ou la tâche planifiée. `RAIDFLOW_RETENTION_MONTHS` doit valoir `12`.

- `raidflow_retention_run` : exécute un lot borné et reprend le curseur enregistré. Aucun identifiant de joueur ou date de coupure personnalisable n’est accepté.
- `raidflow_retention_status` : retourne uniquement l’état agrégé et les compteurs.

La tâche quotidienne, prévue à 04:00 Europe/Paris, appelle les lots jusqu’à `more: false`, au maximum 150 lots par exécution. Si `waitSeconds` est présent, respecter l’attente avant de reprendre (pauses courtes). S’arrêter en cas d’erreur et la signaler ; ne jamais élargir le périmètre ni modifier la durée pour contourner un refus. Relire l’état agrégé à la fin. Les lots inachevés sont repris au passage suivant. Aucune publication ou modification Discord n’est requise.

## Validation

Tests sans réseau réel : confirmation et origine, compte authentifié uniquement, révocation de toutes les sessions, refus d’un ancien jeton après réinscription, nettoyage paginé et reprise après erreur, préservation d’autres profils et clans, cas du clan à membre unique, seuil de 12 mois, comptes historiques, durées techniques, protection de la maintenance et choix d’effacement local. Les mêmes routes sont contrôlées dans le Worker compilé. Aucun compte de production n’est supprimé pour tester le bouton.

État de validation opérationnelle : la tâche quotidienne a été enregistrée. Son premier passage en production n’a pas encore pu être validé car les nouveaux outils de maintenance ne sont pas exposés dans la conversation de publication. Les tests de suppression utilisent exclusivement des données fictives.
