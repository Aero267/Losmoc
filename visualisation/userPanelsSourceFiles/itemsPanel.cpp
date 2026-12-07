#include "..\\userPanelsHeaderFiles\\itemsPanel.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"

#include <QVBoxLayout>
#include <QMenu>
#include <QShortcut>
#include <QMessageBox>

ItemsPanel::ItemsPanel(QWidget *parent):QWidget(parent){
    setupUI();
}

void ItemsPanel::setupUI(){

    QVBoxLayout *itemsPanelLayout = new QVBoxLayout();
    this->setLayout(itemsPanelLayout);

    itemsListWidget = new LosmocListWidget(this);
    itemsListWidget->setMinimumSize(QSize(200, 650));
    itemsListWidget->setSelectionMode(QListWidget::SingleSelection);

    itemsPanelLayout->addWidget(itemsListWidget);

    connect(itemsListWidget, &QListWidget::currentItemChanged, this, &ItemsPanel::itemIsChecked);
    connect(itemsListWidget, &QListWidget::itemChanged, this, &ItemsPanel::changePrimitiveName);

    setupContextMenu();
}

void ItemsPanel::setupContextMenu(){

    // Правый клик → «Удалить»
    itemsListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(itemsListWidget, &QListWidget::customContextMenuRequested,
            this, &ItemsPanel::showContextMenu);

    // Delete на выделенном элементе
    QShortcut *deleteShortcut = new QShortcut(QKeySequence::Delete, itemsListWidget);
    connect(deleteShortcut, &QShortcut::activated,
            this, &ItemsPanel::deleteSelectedPrimitive);
}

void ItemsPanel::showContextMenu(const QPoint &pos){
    QListWidgetItem *item = itemsListWidget->itemAt(pos);
    if (!item) return;

    // Явно подсвечиваем элемент, по которому кликнули
    itemsListWidget->setCurrentItem(item);

    QMenu menu(this);
    QAction *deleteAction = menu.addAction("Удалить");
    deleteAction->setShortcut(QKeySequence::Delete);

    QAction *chosen = menu.exec(itemsListWidget->viewport()->mapToGlobal(pos));
    if (chosen == deleteAction) {
        deletePrimitive(item);
    }
}

void ItemsPanel::deleteSelectedPrimitive(){
    deletePrimitive(itemsListWidget->currentItem());
}

void ItemsPanel::deletePrimitive(QListWidgetItem *item){
    if (!item) return;

    int index = itemsListWidget->row(item);
    if (index < 0 || index >= geometryItemsList.size()) return;

    // Подтверждение удаления
    Primitive *toDelete = geometryItemsList[index];
    const QString name = toDelete->getLabel();

    QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Удаление примитива",
        QString("Удалить «%1»?").arg(name),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No                // по умолчанию — «Нет» (безопасно от случайного Enter)
    );

    if (answer != QMessageBox::Yes) return;

    const bool deletingCurrent = (itemsListWidget->currentItem() == item);

    itemsListWidget->blockSignals(true);

    Primitive *p = geometryItemsList.takeAt(index);
    delete itemsListWidget->takeItem(index);
    delete p;

    itemsListWidget->blockSignals(false);

    if (itemsListWidget->count() == 0) {
        emit noPrimitiveSelected();
    } else if (deletingCurrent) {
        int newRow = qMin(index, itemsListWidget->count() - 1);

        itemsListWidget->blockSignals(true);
        itemsListWidget->setCurrentRow(newRow);
        itemsListWidget->blockSignals(false);

        QListWidgetItem *newCurrent = itemsListWidget->currentItem();
        if (newCurrent) itemIsChecked(newCurrent, nullptr);
    }

    emit primitivesChanged();
}

void ItemsPanel::updateListWidget(){
    if(geometryItemsList.size() != 0)
        for(int i = 0; i < geometryItemsList.size(); i++){
            QListWidgetItem *item = itemsListWidget->item(i);
            item->setText(geometryItemsList[i]->getLabel());
        }
}

void ItemsPanel::changePrimitiveName(QListWidgetItem *item){
    if (!item) return;
    int index = itemsListWidget->row(item);
    if (index < 0 || index >= geometryItemsList.size()) return;   // защита
    geometryItemsList[index]->setLabel(item->text());
}

void ItemsPanel::addPrimitive(const QString &text, const QIcon &icon){

    int primitiveCount = 0;

    if(text == "Квадрат"){
        for(int i = 0; i < geometryItemsList.size(); i++)
            if (geometryItemsList[i]->getClassType() == "Квадрат")
                primitiveCount++;
        Square *square = new Square(QString("Квадрат %1").arg(primitiveCount+1));
        square->setRole(Primitive::Role::Domain); // по умолчанию — расчётная область
        geometryItemsList.append(square);
        QListWidgetItem *item = new QListWidgetItem(icon, square->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
        itemsListWidget->setCurrentItem(item);
    }
    else if(text == "Прямоугольник"){
        for(int i = 0; i < geometryItemsList.size(); i++)
            if (geometryItemsList[i]->getClassType() == "Прямоугольник")
                primitiveCount++;
        Rectangle *rectangle = new Rectangle(QString("Прямоугольник %1").arg(primitiveCount+1));
        rectangle->setRole(Primitive::Role::Domain); // по умолчанию — расчётная область
        geometryItemsList.append(rectangle);
        QListWidgetItem *item = new QListWidgetItem(icon, rectangle->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
        itemsListWidget->setCurrentItem(item);
    }
    else if(text == "Круг"){
        for(int i = 0; i < geometryItemsList.size(); i++)
            if (geometryItemsList[i]->getClassType() == "Круг")
                primitiveCount++;
        Circle *circle = new Circle(QString("Круг %1").arg(primitiveCount+1));
        circle->setRole(Primitive::Role::Body); // по умолчанию — тело, вырезается из сетки
        geometryItemsList.append(circle);
        QListWidgetItem *item = new QListWidgetItem(icon, circle->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
        itemsListWidget->setCurrentItem(item);
    }
    else if(text == "Линия"){
        for(int i = 0; i < geometryItemsList.size(); i++)
            if (geometryItemsList[i]->getClassType() == "Линия")
                primitiveCount++;
        Line *line = new Line(QString("Линия %1").arg(primitiveCount+1));
        line->setRole(Primitive::Role::BoundaryLine);
        geometryItemsList.append(line);
        QListWidgetItem *item = new QListWidgetItem(icon, line->getLabel());
        item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        itemsListWidget->addItem(item);
        itemsListWidget->setCurrentItem(item);
    }
    // Ветка «Полигон/Импорт» намеренно убрана — для неё нет классов модели,
    // добавление в список без объекта в geometryItemsList ломало индексы.
}

void ItemsPanel::itemIsChecked(QListWidgetItem *current, QListWidgetItem *previous){

    Q_UNUSED(previous);
    if (!current) return;

    int index = itemsListWidget->row(current);
    if (index < 0 || index >= geometryItemsList.size()) return;

    if (geometryItemsList[index]->getClassType() == "Квадрат")
        emit primitiveIsChecked(tr("Квадрат"), dynamic_cast<Square*>(geometryItemsList[index]));
    else if (geometryItemsList[index]->getClassType() == "Прямоугольник")
        emit primitiveIsChecked(tr("Прямоугольник"), dynamic_cast<Rectangle*>(geometryItemsList[index]));
    else if (geometryItemsList[index]->getClassType() == "Круг")
        emit primitiveIsChecked(tr("Круг"), dynamic_cast<Circle*>(geometryItemsList[index]));
    else if (geometryItemsList[index]->getClassType() == "Линия")
        emit primitiveIsChecked(tr("Линия"), dynamic_cast<Line*>(geometryItemsList[index]));
}