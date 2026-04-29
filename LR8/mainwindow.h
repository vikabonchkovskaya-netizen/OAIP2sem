#pragma once
#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QTabWidget>
#include <QTableWidget>
#include <memory>
#include "task3.h"
#include "task2_array.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    // Для BST (Задание 1 и 3)
    using TreeType = Map<int, QString>;
    TreeType* bstMap;
    QGraphicsView* bstView;
    QGraphicsScene* bstScene;

    // Для Heap (Задание 2)
    using HeapType = BinaryHeapArray<int>;
    HeapType* heap;
    QGraphicsView* heapView;
    QGraphicsScene* heapScene;
    QTableWidget* heapTable;

    // Общие элементы
    QLineEdit* bstKeyInput;
    QLineEdit* bstValueInput;
    QLabel* bstStatusLabel;
    QLabel* bstInfoLabel;

    QLineEdit* heapInput;
    QLabel* heapStatusLabel;
    QLabel* heapInfoLabel;

    void applyPinkStyle();
    void drawBST();
    void drawBSTNode(std::shared_ptr<typename TreeType::Node> node,
                     qreal x, qreal y, qreal dx, qreal level);
    void drawHeap();
    void drawHeapTree();
    void updateHeapTable();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // BST слоты
    void onAddToBST();
    void onRemoveFromBST();
    void onFindInBST();
    void onTraverseBST();

    // Heap слоты
    void onAddToHeap();
    void onPopFromHeap();
    void onFindInHeap();
    void onClearHeap();

    // Общие слоты
    void onClearAll();
    void onAbout();
};
