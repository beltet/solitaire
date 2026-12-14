# Translation and resource CMakeLists.txt
# Add to top-level CMakeLists.txt

# ---- Translations ----
set(QT_TRANSLATIONS_DIR "${CMAKE_INSTALL_DATADIR}/solitaire/translations")

qt_add_translation(QM_FILES translations/solitaire_sv.ts)

add_custom_target(translations ALL DEPENDS ${QM_FILES})
set_target_properties(translations PROPERTIES
    FOLDER "Resources"
)

install(FILES ${QM_FILES}
    DESTINATION "${QT_TRANSLATIONS_DIR}"
)

# ---- Icon resources ----
# Generate icon SVGs programmatically at build time
# For now, create a minimal icon set
