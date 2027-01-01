# Vérifier le mode « Ce téléphone » · 1.0.26

Utilisez un compte fictif et un appareil de test. Évitez de publier vos adresses, journaux ou données réseau.

1. Démarrez Vault Server et sélectionnez **Ce téléphone**. Ouvrez le coffre avec le lien de l’application. L’adresse sur le téléphone doit rester `https://127.0.0.1:8223`.
2. Activez un VPN puis changez de réseau Wi-Fi. Le choix explicite **Ce téléphone** doit rester sélectionné. Vérifiez aussi après un redémarrage du serveur. L’accès depuis un deuxième appareil doit être fermé.
3. En mode **À la maison**, utilisez un réseau de confiance et testez l’adresse affichée depuis un autre appareil. Autorisez les icônes uniquement si vous acceptez de contacter les sites. Ouvrez le coffre, attendez le téléchargement et actualisez la page.
4. Revenez à **Ce téléphone**. Vérifiez que le deuxième appareil ne peut plus synchroniser. Les éléments déjà en cache dans Bitwarden peuvent rester visibles. Le coffre local doit répondre et les logos enregistrés rester disponibles.
5. Pour observer les communications, distinguez le processus de Vault Server du navigateur et des fournisseurs de sauvegarde. Vérifiez que le téléchargement de logos et le contrôle de version sont suspendus. Un outil de capture utilisant le VPN Android peut remplacer votre VPN actif.
6. Si vous disposez d’un VPN privé, répétez le test avec **Partout**, puis revenez à **Ce téléphone**. Le verrouillage automatique reste indépendant du mode choisi.

## Résultats du 2 janvier 2027

Sur Linux ARM64, trois changements de relais HTTPS simulés ont conservé la même connexion locale et le même processus Vaultwarden. Les anciennes connexions de test ont été fermées. Le filtre du lanceur a bloqué les essais de connexion IPv4 et IPv6 et d’envoi UDP. Les tests de sélection du réseau ont couvert le VPN actif, le Wi-Fi de confiance et le retour au téléphone. Une copie de sécurité sur données fictives a conservé la base, ses fichiers annexes et les pièces jointes.

Ces essais ne valident pas une installation sur téléphone physique ni tous les comportements des navigateurs, des VPN et des services Android. La restriction des sorties du moteur ne coupe pas Internet pour l’ensemble du téléphone.
