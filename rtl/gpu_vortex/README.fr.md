# GPU Vortex

*[English version](README.md)*

Le GPU est basé sur **Vortex** (ADR-010), © Georgia Tech Research Corporation, sous licence Apache 2.0.

Ses sources sont dans le fork du projet, https://github.com/EuroOpenPower/vortex. Elles ne sont pas copiées ici : FuseSoC les récupère au commit figé dans [`fusesoc.conf`](../../fusesoc.conf) (ADR-013 : pas de sous-module Git, car ce dépôt utilise SHA-256).

```sh
pip install fusesoc                     # FuseSoC >= 2.0
fusesoc library update                  # récupère Vortex dans fusesoc_libraries/vortex/
git -C fusesoc_libraries/vortex submodule update --init --recursive   # dépendances third_party/ propres à Vortex
```

**Limites connues (à faire) :**
* Vortex ne fournit pas de fichier `.core` pour FuseSoC : FuseSoC récupère les sources, mais il faudra écrire dans ce dossier un fichier `.core` décrivant le RTL avant de pouvoir le construire avec FuseSoC.
* Vortex a ses propres sous-modules Git (`third_party/` : cvfpu, HardFloat, Berkeley SoftFloat, Ramulator 2, cocogfx). FuseSoC ne les récupère pas (constaté avec FuseSoC 2.4.7), d'où la commande supplémentaire ci-dessus. Leurs licences doivent être vérifiées et listées dans `NOTICE.md` avant usage.

Pour passer à une version plus récente de Vortex, changer `sync-version` dans `fusesoc.conf` par une pull request. Les modifications de Vortex lui-même se font dans le fork `EuroOpenPower/vortex`. Le RTL propre au projet (contrôleur VRAM, lien avec le CPU, anneau de commandes) sera placé dans ce dossier.
