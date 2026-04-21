import QtQuick 2.0
import QtQuick.Controls 2.0
Rectangle{
    width:400
    height: 300
    color:"#2c3e50"
    property real currentValue:0
    Text{
        id:valueText
        anchors.centerIn:parent
        text:currentValue.toFixed(2)
        font.pixelSize: 48
        color:"white"
    }
 currentValue: dataManager.currentValue
    Behavior on currentValue {
        SequentialAnimation{
            PropertyAnimation{target:valueText;property:"scale";to:1.2;duration: 100}
            PropertyAnimation{target:valueText;property:"scale";to:1.0;duration: 100}
        }
    }
}
