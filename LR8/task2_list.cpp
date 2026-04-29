// task2_heap_list.cpp
// Пустой — реализация в заголовке (шаблоны)
// Сборка как динамической библиотеки:
// 1. Создайте task2_heap_list.pro:
//    TEMPLATE = lib
//    CONFIG += dynamic
//    TARGET = BinaryHeapList
//    QMAKE_CXXFLAGS += -DHEAP_DYNAMIC_EXPORT
//    HEADERS += task2_heap_list.h
// 2. Соберите библиотеку
// 3. Подключите в основном проекте через LIBS += -L$$OUT_PWD -lBinaryHeapList
