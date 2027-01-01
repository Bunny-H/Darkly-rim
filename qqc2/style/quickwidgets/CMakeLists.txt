add_library(darklyrimquickwidgets MODULE)
target_sources(darklyrimquickwidgets PRIVATE
    framedriver.cpp
    framedriver.h
    quickwidgetinterface.h
    quickwidgetplugin.cpp
)
target_link_libraries(darklyrimquickwidgets PRIVATE Qt6::QuickWidgets Qt6::Widgets)
install(TARGETS darklyrimquickwidgets DESTINATION ${KDE_INSTALL_QTPLUGINDIR}/darkly-rim)
