kcoreaddons_add_plugin(darklyRimFloatingTitlebar
    SOURCES floatingTitlebar.cpp
    INSTALL_NAMESPACE "kwin/effects/plugins"
)
target_link_libraries(darklyRimFloatingTitlebar
    PRIVATE
        KWin::kwin
        KDecoration3::KDecoration
)
