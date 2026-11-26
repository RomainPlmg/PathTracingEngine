# TODO : Path tracer présentable en démo

Ordre recommandé : phases dans l'ordre, chacune améliore visiblement la démo.

## MVP (démo "potable")
- [ ] Accumulation + rebonds + roulette russe + tonemapping
- [ ] Diffus / métal / verre / émissif
- [ ] Cornell Box + HDRI
- [ ] NEE + MIS
- [ ] Un mesh avec BVH
- [ ] Denoiser + screenshot + ImGui propre

---

## Phase 1 : Fondations du rendu
- [x] Accumulation progressive (buffer HDR `RGBA32F`, moyenne cumulative, compteur de samples)
- [x] Reset de l'accumulation (caméra bouge / paramètre ImGui change)
- [ ] Rebonds multiples (`maxBounces` réglable, throughput)
- [ ] Roulette russe
- [ ] Seed RNG par pixel + frame, sans corrélation visible
- [ ] Tonemapping (ACES ou AgX) + sRGB en sortie
- [ ] Anti-aliasing par jitter sous-pixel
- [ ] Resize fenêtre : recréer les textures + reset accumulation

## Phase 2 : Matériaux
- [ ] Diffus Lambertien (cosine-weighted sampling)
- [ ] Métal (GGX ou fuzz), rugosité
- [ ] Diélectrique : réfraction, Fresnel (Schlick), TIR
- [ ] Émissif
- [ ] Buffer de matériaux GPU indexé par primitive, éditable via ImGui
- [ ] (Bonus) BRDF PBR métal/rugosité unifiée

## Phase 3 : Géométrie et scène
- [ ] Primitives : sphère, plan, quad/box
- [ ] Triangles + chargement de mesh (glTF/OBJ)
- [ ] BVH (build CPU SAH/binned, traversée GPU avec pile)
- [ ] Transformations d'instances (optionnel)
- [ ] Normales lissées + UV
- [ ] Scènes de démo : Cornell Box, sphères de matériaux sur un sol

## Phase 4 : Éclairage
- [ ] Environment map HDRI (`.hdr`, importance sampling de préférence)
- [ ] Ciel procédural en fallback
- [ ] Next Event Estimation
- [ ] MIS (BSDF + lumière)
- [ ] Area lights (quad/sphère), directionnelle éventuellement
- [ ] Clamp des fireflies

## Phase 5 : Caméra
- [ ] Profondeur de champ (aperture + focus distance)
- [ ] FOV et exposition réglables
- [ ] Bookmarks de positions de caméra
- [ ] Vitesse de déplacement réglable, mouvement fluide

## Phase 6 : Débruitage et performance
- [ ] Denoiser (Intel OIDN ou À-trous/SVGF maison)
- [ ] G-buffer auxiliaire (albedo, normales)
- [ ] Samples par frame réglables
- [ ] Mode preview (basse qualité en mouvement, pleine qualité à l'arrêt)
- [ ] Profiling GPU (timestamps) dans ImGui
- [ ] Build Release testé

## Phase 7 : UI et expérience de démo
- [ ] Panneau ImGui : samples, FPS/ms, résolution, bounces, exposition, tonemap, denoise
- [ ] Éditeur de matériaux + picking par clic
- [ ] Sélecteur de scène / HDRI
- [ ] Screenshot (PNG/EXR)
- [ ] Vues de debug : normales / albedo / profondeur / heatmap BVH
- [ ] Pause/reprise du rendu

## Phase 8 : Robustesse et packaging
- [ ] Zéro crash au resize / minimisation / alt-tab
- [ ] Validation layers propres
- [ ] Erreurs lisibles (shader / GPU non supporté)
- [ ] Shaders compilés embarqués dans `assets/` (DXIL + SPIR-V/MSL si multiplateforme)
- [ ] Chemins relatifs pour les assets
- [ ] Build CMake reproductible
- [ ] README (screenshots, build, contrôles)
- [ ] Release zippée testée sur une autre machine

## Phase 9 : Préparation de la démo
- [ ] 3 à 4 scènes : Cornell Box, matériaux (verre/métal), HDRI, mesh complexe (dragon/Sponza)
- [ ] Résolution et paramètres fixés pour la machine de présentation
- [ ] Scénario : convergence progressive, denoiser on/off, changement de matériau en direct
- [ ] Rendus de secours (screenshots/vidéo)
- [ ] Répétition sur la machine finale
