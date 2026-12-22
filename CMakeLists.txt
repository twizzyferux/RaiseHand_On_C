cmake_minimum_required(VERSION 3.21)
project(RaiseHand VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core Gui Qml Quick QuickControls2 QuickDialogs2 Sql Network Multimedia
)

qt_standard_project_setup(REQUIRES 6.5)

option(RAISEHAND_PC "Отдельный ПК-билд того же приложения" OFF)

qt_add_executable(RaiseHand
    src/main.cpp
    src/app/Application.cpp
    src/app/Application.hpp
    src/app/NoticeBoard.cpp
    src/app/NoticeBoard.hpp
    src/core/AuthService.cpp
    src/core/AvatarGate.cpp
    src/core/AvatarGate.hpp
    src/core/AuthService.hpp
    src/core/ChatService.cpp
    src/core/ChatService.hpp
    src/core/RemoteApi.cpp
    src/core/RemoteApi.hpp
    src/core/PrefsStore.cpp
    src/core/PrefsStore.hpp
    src/core/SoundFx.cpp
    src/core/SoundFx.hpp
    src/core/Session.cpp
    src/core/Session.hpp
    src/core/Password.hpp
    src/db/Database.cpp
    src/db/Database.hpp
    src/models/ChatListModel.cpp
    src/models/ChatListModel.hpp
    src/models/GroupListModel.cpp
    src/models/GroupListModel.hpp
    src/models/MessageListModel.cpp
    src/models/MessageListModel.hpp
    resources.qrc
    sprites.qrc
)

set_source_files_properties(qml/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(qml/I18n.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(RaiseHand
    URI RaiseHand
    VERSION 1.0
    SOURCES
        src/core/CallService.cpp
        src/core/CallService.hpp
        src/core/VideoStage.cpp
        src/core/VideoStage.hpp
        src/core/GifView.cpp
        src/core/GifView.hpp
        src/core/GalleryService.cpp
        src/core/GalleryService.hpp
    QML_FILES
        qml/Main.qml
        qml/AccentGlyph.qml
        qml/Welcome.qml
        qml/WelcomeBubbles.qml
        qml/WelcomeCircle.qml
        qml/Login.qml
        qml/RegFlow.qml
        qml/RegName.qml
        qml/RulesConsent.qml
        qml/RegPassword.qml
        qml/RegSchool.qml
        qml/SuggestList.qml
        qml/RegWork.qml
        qml/RegProof.qml
        qml/RegContact.qml
        qml/RegDone.qml
        qml/RegProgress.qml
        qml/PasswordField.qml
        qml/PasswordMeter.qml
        qml/PasswordRule.qml
        qml/PillField.qml
        qml/Home.qml
        qml/NavBar.qml
        qml/ChatsPage.qml
        qml/GroupsPage.qml
        qml/SearchPage.qml
        qml/NewChatPage.qml
        qml/SettingsPage.qml
        qml/DataMemoryPage.qml
        qml/SettingsTogglesPage.qml
        qml/SettingsSectionLabel.qml
        qml/SettingsSwitchRow.qml
        qml/SettingsChipRow.qml
        qml/SettingsNavRow.qml
        qml/PasswordSettingsPage.qml
        qml/ProfileSettingsPage.qml
        qml/AvatarSettingsPage.qml
        qml/PrivacySettingsPage.qml
        qml/NotificationsSettingsPage.qml
        qml/AppearanceSettingsPage.qml
        qml/AppIconSettingsPage.qml
        qml/BubblesSettingsPage.qml
        qml/LanguageSettingsPage.qml
        qml/TipsSettingsPage.qml
        qml/HelpSettingsPage.qml
        qml/FaqSettingsPage.qml
        qml/FoldersSettingsPage.qml
        qml/LogsSettingsPage.qml
        qml/AppStack.qml
        qml/AppList.qml
        qml/AppPopup.qml
        qml/HitArea.qml
        qml/LikeMark.qml
        qml/FavoritesAvatar.qml
        qml/ReceiptTicks.qml
        qml/NetWait.qml
        qml/EdgeBack.qml
        qml/BlacklistSettingsPage.qml
        qml/ChatView.qml
        qml/MediaSheet.qml
        qml/CallScreen.qml
        qml/ContactProfile.qml
        qml/GroupProfile.qml
        qml/QuestionsPage.qml
        qml/Theme.qml
        qml/I18n.qml
        qml/GlassButton.qml
        qml/SpriteButton.qml
        qml/KitIconButton.qml
        qml/SmoothImage.qml
        qml/LiquidGlass.qml
        qml/SoftCard.qml
        qml/PageHeader.qml
        qml/RegChrome.qml
        qml/AvatarCircle.qml
        qml/CustomTitleBar.qml
)

target_include_directories(RaiseHand PRIVATE src src/core)
if(RAISEHAND_PC)
    target_compile_definitions(RaiseHand PRIVATE RAISEHAND_PC=1)
    set_target_properties(RaiseHand PROPERTIES OUTPUT_NAME RaiseHandPC)
endif()
target_link_libraries(RaiseHand PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2 Qt6::QuickDialogs2
    Qt6::Sql Qt6::Network Qt6::Multimedia
)
if(WIN32)
    target_link_libraries(RaiseHand PRIVATE advapi32 ole32 shell32 dwmapi)
endif()
set_target_properties(RaiseHand PROPERTIES WIN32_EXECUTABLE TRUE MACOSX_BUNDLE TRUE)

# Звук уведомлений тянет Qt Multimedia — без этой DLL exe не стартует
if(WIN32)
    add_custom_command(TARGET RaiseHand POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:Qt6::Multimedia>"
            "$<TARGET_FILE_DIR:RaiseHand>"
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:RaiseHand>/multimedia"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${Qt6_DIR}/../../../plugins/multimedia/windowsmediaplugin.dll"
            "$<TARGET_FILE_DIR:RaiseHand>/multimedia/windowsmediaplugin.dll"
        COMMENT "Deploy Qt6Multimedia next to RaiseHand.exe"
    )
endif()

# Иконки приложения (герб) рядом с exe — Appearance → «Иконка приложения»
set(RAISEHAND_APP_ICONS_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../assets/images/branding/app-icons")
if(EXISTS "${RAISEHAND_APP_ICONS_SRC}")
    add_custom_command(TARGET RaiseHand POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:RaiseHand>/app-icons"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${RAISEHAND_APP_ICONS_SRC}"
            "$<TARGET_FILE_DIR:RaiseHand>/app-icons"
        COMMENT "Copy app-icons next to RaiseHand.exe"
    )
endif()
