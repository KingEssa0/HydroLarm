# Sourced assembly CAD

U1: `ESP32-C3-SuperMini-source.stp` was downloaded unchanged from https://github.com/mrtnvgr/KiCad_ESP32-C3-SuperMini/blob/master/ESP32-C3-SuperMini.stp . This is community CAD, not an Espressif manufacturing model. Model hole centers were measured rather than assuming the repository footprint matches the model. Translation (9, -11.03, 11.55) mm aligns both 8-pin rows to the carrier at 2.54 mm pitch and 15.24 mm row separation. Module copper-pad underside sits 11 mm above carrier front.

U2: `SparkFun-HX711-source.stp` is Thibault Martin’s HX711.stp, downloaded after GrabCAD sign-in from https://grabcad.com/library/sparkfun-hx711-load-cell-amplifier-1 . Original source is preserved. `SparkFun-HX711-compatible.step` is an OpenCascade STEP normalization of the same geometry; no substitute geometry was modeled. The source includes both male headers, so no extra male strips are attached. Model translation is (15.24, -11.43, 11.5) mm. Board size is 30.48 × 22.86 mm. Source hole centers deviate from the exact manufacturer/carrier grid by approximately 0.014 mm; original header pins have an additional approximately 0.03 mm placement deviation. The author describes the board outline as exact and notes small component placement may be shifted.

Other component packages and all female sockets and U1 male headers: STEP models copied from the installed KiCad 10 library. Paths are project-relative, so no global KiCad model installation is needed. The carrier board was not rerouted or electrically changed by this model update.

All 11 electronic footprints have STEP attachments. H1 and H2 are bare mounting holes; their holes are cut in the exported board and do not need component bodies. See ../checks/model-audit.json for file hashes and model inventory.

The complete STEP uses the carrier center as XY origin: KiCad (132, 118.5) mm. The board substrate occupies X ±32 mm and Y ±18.5 mm. USB overhang and leads extend beyond this substrate envelope, as they should. PCB bottom is Z=0. Fusion places the assembly using one rigid transform, keeping all component positions exactly as exported from KiCad.

These CAD files describe the selected nominal parts; compare purchased module variants and socket heights before fabrication.
