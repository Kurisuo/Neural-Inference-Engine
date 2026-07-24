# ============================== STUDY BANK ==============================
# PROJECT_CONTEXT_1.md §5 lists this file at repo root.
#
# TODO(you): wire the build. Suggested targets (names are yours to choose):
#   - demo              — link src/main.cpp + engine .cpp objects
#   - test_matrix       — Phase 1
#   - test_activations  — Phase 2
#   - test_network      — Phase 2
#   - test_validation   — Phase 3 gate
#   - clean
#
# Engine sources currently split as .cpp:
#   src/Matrix.cpp  src/Layer.cpp  src/Network.cpp
# Header-only (do NOT compile as translation units unless you split them):
#   src/activations.h  src/WeightLoader.h
#
# Needs: C++17 (or your chosen standard), -I src, asserts ON while learning
# (-DNDEBUG turns them off — leave that for release later).
#
# Windows note: if you use MinGW make, `mkdir -p` / `rm -rf` differ from
# PowerShell — pick one toolchain and keep recipes consistent.
# =======================================================================

.PHONY: all clean
all:
	@echo "TODO(you): add demo / test_* recipes — see study bank above."

clean:
	@echo "TODO(you): remove build artifacts."
