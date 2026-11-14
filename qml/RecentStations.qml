import QtQuick 2.12
import QtQuick.Layouts 1.12

// The last few different stations heard, so their callsign and name stay in
// view during a QSO. The one talking right now is marked green.
ColumnLayout {
    id: recent
    property var app

    spacing: app.gu * 0.4
    visible: stations.count > 0

    AppLabel {
        text: qsTr("Recently heard")
        font.pixelSize: app.fontSecondary
        color: app.colorSecondaryText
    }

    Repeater {
        id: stations
        model: Radio.recentStations

        RowLayout {
            Layout.fillWidth: true
            spacing: app.gu

            Rectangle {
                width: app.gu * 0.6
                Layout.fillHeight: true
                color: model.active ? app.colorReceive : app.colorBorder
            }
            AppLabel {
                text: app.stationName(model.sourceId, model.sourceCall)
                font.bold: true
            }
            AppLabel {
                Layout.fillWidth: true
                text: Radio.lookup.revision >= 0 ? Radio.lookup.operatorText(model.sourceId) : ""
                elide: Text.ElideRight
                font.pixelSize: app.fontSecondary
                color: app.colorSecondaryText
            }
            AppLabel {
                text: model.time
                font.pixelSize: app.fontSecondary
                color: app.colorSecondaryText
            }
        }
    }
}
