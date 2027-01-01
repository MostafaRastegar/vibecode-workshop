#ifndef QT_TODO_APP_STYLE_H
#define QT_TODO_APP_STYLE_H

#include <QString>

inline QString appStyleSheet()
{
    return QStringLiteral(R"QSS(
QWidget {
    font-family: "Vazirmatn", "Noto Sans Arabic", sans-serif;
    color: #46283A;
}
QMainWindow, QWidget#MainArea, QDialog#TaskDialog {
    background: #FDF4FA;
}
QFrame#Sidebar {
    background: #FFFFFF;
    border-left: 1px solid #F7E3EC;
}
QLabel { background: transparent; }
QLabel#BrandTitle {
    font-size: 19px;
    font-weight: 800;
    color: #3D2233;
}
QLabel#BrandSubtitle, QLabel#SectionLabel {
    color: #A0677F;
    font-size: 10px;
    font-weight: 800;
}
QLabel#BrandIcon {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #FF7AB4, stop:1 #F24191);
    color: #FFFFFF;
    border-radius: 11px;
    font-size: 18px;
    font-weight: 900;
}
QPushButton#NavButton {
    text-align: right;
    padding: 10px 14px;
    border-radius: 13px;
    border: none;
    background: transparent;
    color: #6B4257;
    font-size: 13px;
    font-weight: 600;
}
QPushButton#NavButton:hover {
    background: #FFF0F7;
}
QPushButton#NavButton:checked {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FF7DB8, stop:1 #F24191);
    color: #FFFFFF;
}
QPushButton#NewTaskSoft {
    text-align: right;
    background: #FFF0F6;
    color: #D6337E;
    border: none;
    border-radius: 13px;
    padding: 10px 14px;
    font-size: 12px;
    font-weight: 800;
}
QPushButton#NewTaskSoft:hover {
    background: #FFE3EF;
}
QPushButton#PrimaryButton {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FF7DB8, stop:1 #F24191);
    color: #FFFFFF;
    border: none;
    border-radius: 14px;
    padding: 11px 20px;
    font-size: 13px;
    font-weight: 800;
}
QPushButton#PrimaryButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FF92C3, stop:1 #F65BA1);
}
QLabel#PageTitle {
    font-size: 25px;
    font-weight: 900;
    color: #3D2233;
}
QLabel#PageSubtitle {
    color: #A0677F;
    font-size: 12px;
    font-weight: 600;
}
QLineEdit#SearchInput {
    background: #FFFFFF;
    border: 1px solid #F7E3EC;
    border-radius: 14px;
    padding: 9px 14px;
    color: #46283A;
    font-size: 13px;
}
QLineEdit#SearchInput:focus {
    border: 1px solid #F58CBC;
}
QComboBox#FilterCombo, QComboBox#DialogInput {
    background: #FFFFFF;
    border: 1px solid #F7E3EC;
    border-radius: 14px;
    padding: 8px 14px;
    color: #6B4257;
    font-size: 12px;
    font-weight: 600;
}
QComboBox#DialogInput {
    border-radius: 10px;
    padding: 8px 10px;
    font-size: 13px;
    min-height: 18px;
}
QComboBox#FilterCombo {
    min-width: 150px;
}
QComboBox::drop-down {
    border: none;
    width: 26px;
    subcontrol-origin: padding;
    subcontrol-position: center left;
}
QComboBox::down-arrow {
    image: url(:/assets/chevron-down.png);
    width: 12px;
    height: 8px;
}
QComboBox QAbstractItemView {
    background: #FFFFFF;
    border: 1px solid #F3D5E4;
    selection-background-color: #FFE3F0;
    selection-color: #46283A;
    outline: 0;
    padding: 4px;
}
QFrame#ColumnTodo {
    background: #FFD9E8;
    border-radius: 24px;
}
QFrame#ColumnDoing {
    background: #FFEBBC;
    border-radius: 24px;
}
QFrame#ColumnDone {
    background: #CFF5E4;
    border-radius: 24px;
}
QLabel#ColumnTitle {
    font-size: 15px;
    font-weight: 800;
    color: #46283A;
}
QLabel#CountBadge {
    background: rgba(255, 255, 255, 0.8);
    color: #7A4B63;
    border-radius: 9px;
    padding: 2px 9px;
    font-size: 11px;
    font-weight: 800;
}
QLabel#EmptyLabel {
    color: rgba(70, 40, 58, 0.45);
    font-size: 12px;
    font-weight: 600;
    padding: 24px 0;
}
QScrollArea#ColumnScroll {
    background: transparent;
    border: none;
}
QScrollBar:vertical {
    background: transparent;
    width: 6px;
    margin: 2px;
}
QScrollBar::handle:vertical {
    background: rgba(160, 103, 127, 0.35);
    border-radius: 3px;
    min-height: 24px;
}
QScrollBar::add-line, QScrollBar::sub-line {
    height: 0;
}
QScrollBar::add-page, QScrollBar::sub-page {
    background: transparent;
}
QFrame#TaskCard {
    background: #FFFFFF;
    border: 1px solid #F8E7F0;
    border-radius: 18px;
}
QFrame#TaskCard:hover {
    border: 1px solid #F6A9CB;
}
QFrame#DropIndicator {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FF7DB8, stop:1 #F24191);
    border-radius: 2px;
}
QLabel#CardTitle {
    color: #3D2233;
    font-size: 14px;
    font-weight: 800;
}
QLabel#CardDescription {
    color: #8A6478;
    font-size: 12px;
    font-weight: 500;
}
QLabel#Chip {
    border-radius: 9px;
    padding: 3px 9px;
    font-size: 11px;
    font-weight: 800;
}
QLabel#Chip[tone="pink"] {
    background: #FFE3EE;
    color: #C42C77;
}
QLabel#Chip[tone="green"] {
    background: #DDF7EA;
    color: #1B8A5A;
}
QLabel#Chip[tone="yellow"] {
    background: #FFEFC2;
    color: #9A6B00;
}
QLabel#Chip[tone="purple"] {
    background: #EDE4FF;
    color: #6B3FA0;
}
QLabel#Chip[tone="red"] {
    background: #FFD9E2;
    color: #C2185B;
}
QLabel#Chip[tone="gray"] {
    background: #F2EAF0;
    color: #8A6478;
}
QToolButton#CardMenuButton, QToolButton#ColumnMenuButton {
    background: transparent;
    border: none;
    border-radius: 8px;
    color: #A0677F;
    font-size: 16px;
    font-weight: 900;
    padding: 0 5px;
}
QToolButton#CardMenuButton:hover {
    background: #FFF0F6;
}
QToolButton#ColumnMenuButton:hover {
    background: rgba(255, 255, 255, 0.7);
}
QPushButton#CheckButton {
    background: #FFFFFF;
    border: 2px solid #F2B8D2;
    border-radius: 11px;
    color: transparent;
    font-weight: 900;
    padding: 0;
}
QPushButton#CheckButton:hover {
    border: 2px solid #F06FA8;
}
QPushButton#CheckButton:checked {
    background: #1FA97A;
    border: 2px solid #1FA97A;
    color: #FFFFFF;
}
QPushButton#AddCardButton {
    background: rgba(255, 255, 255, 0.55);
    color: #A0677F;
    border: none;
    border-radius: 12px;
    padding: 10px;
    font-size: 12px;
    font-weight: 800;
}
QPushButton#AddCardButton:hover {
    background: #FFFFFF;
    color: #D6337E;
}
QFrame#TipCard {
    background: #FFF4D6;
    border-radius: 18px;
}
QLabel#TipTitle {
    color: #7A5A00;
    font-size: 12px;
    font-weight: 800;
}
QLabel#TipText {
    color: #7A5A00;
    font-size: 11px;
    font-weight: 500;
}
QLabel#Avatar {
    background: #9B6BE8;
    color: #FFFFFF;
    border-radius: 16px;
    font-size: 13px;
    font-weight: 800;
}
QMenu {
    background: #FFFFFF;
    border: 1px solid #F3D5E4;
    border-radius: 12px;
    padding: 6px;
}
QMenu::item {
    padding: 7px 18px;
    border-radius: 8px;
    color: #46283A;
    font-size: 12px;
    font-weight: 600;
}
QMenu::item:selected {
    background: #FFE3F0;
}
QMenu::separator {
    height: 1px;
    background: #F7E3EC;
    margin: 5px 8px;
}
QFrame#Toast {
    background: #3B2433;
    border-radius: 14px;
}
QLabel#ToastLabel {
    color: #FFFFFF;
    font-size: 12px;
    font-weight: 700;
}
QPushButton#ToastUndo {
    background: #5A3A50;
    color: #FFC7DD;
    border: none;
    border-radius: 9px;
    padding: 6px 14px;
    font-size: 11px;
    font-weight: 800;
}
QPushButton#ToastUndo:hover {
    background: #6B4560;
}
QLabel#DialogTitle {
    color: #3D2233;
    font-size: 19px;
    font-weight: 900;
}
QLabel#FieldLabel {
    color: #7A4B63;
    font-size: 12px;
    font-weight: 800;
}
QLineEdit#DialogInput, QTextEdit#DialogInput, QDateEdit#DialogInput {
    background: #FFFFFF;
    border: 1px solid #F3D5E4;
    border-radius: 10px;
    padding: 8px 10px;
    color: #46283A;
    font-size: 13px;
    min-height: 18px;
}
QTextEdit#DialogInput {
    padding: 6px 8px;
}
QLineEdit#DialogInput:focus, QTextEdit#DialogInput:focus, QDateEdit#DialogInput:focus, QComboBox#DialogInput:focus {
    border: 1px solid #F58CBC;
}
QDateEdit#DialogInput::up-button, QDateEdit#DialogInput::down-button {
    width: 0;
    border: none;
}
QPushButton#DialogPrimary {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FF7DB8, stop:1 #F24191);
    color: #FFFFFF;
    border: none;
    border-radius: 12px;
    padding: 10px 22px;
    font-size: 13px;
    font-weight: 800;
}
QPushButton#DialogCancel {
    background: #FFFFFF;
    border: 1px solid #F3D5E4;
    border-radius: 12px;
    padding: 10px 22px;
    color: #6B4257;
    font-size: 13px;
    font-weight: 700;
}
QLabel#ErrorLabel {
    color: #D6336C;
    font-size: 11px;
    font-weight: 700;
}
)QSS");
}

#endif  // QT_TODO_APP_STYLE_H
