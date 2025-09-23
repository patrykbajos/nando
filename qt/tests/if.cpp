#include <QObject>
#include <QTest>

#include "../cmd.h"

class InterfaceTest: public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() {}

    void cleanupTestCase() {}

    void sizeOfCmdStructs()
    {
        // Types
        QCOMPARE(sizeof(Cmd), 1u);
        QCOMPARE(sizeof(CmdFlags), 1u);
        // Commands
        QCOMPARE(sizeof(ReadCmd), 18u);
        QCOMPARE(sizeof(WriteStartCmd), 18u);
        QCOMPARE(sizeof(WriteDataCmd), 2u);
        QCOMPARE(sizeof(WriteEndCmd), 1u);
        QCOMPARE(sizeof(EraseCmd), 18u);
        QCOMPARE(sizeof(ConfCmd), 23u);
    }

    void sizeOfRespStructs()
    {   
        // Types
        QCOMPARE(sizeof(FwVersion), 4u);
        QCOMPARE(sizeof(ChipId), 5u);
        // Responses
        #define RESP_HEADER_SIZE 2u
        QCOMPARE(sizeof(RespHeader), RESP_HEADER_SIZE);
    }
};

QTEST_MAIN(InterfaceTest)
#include "if.moc"