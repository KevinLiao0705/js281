Imports System.IO.Ports
Imports System.Text

Public Class mainform
    Dim RS232 As SerialPort
    Private Sub mainform_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        'all set button
        setpusbutt1.Visible = False
        setpusbutt2.Visible = False
        setpusbutt3.Visible = False
        setpusbutt4.Visible = False
        setpusbutt5.Visible = False
        setpusbutt6.Visible = False
        setpusbutt7.Visible = False
        setpusbutt8.Visible = False
        setpusbutt9.Visible = False
        setpusbutt10.Visible = False
        setpusbutt11.Visible = False
        setpusbutt12.Visible = False
        setpusbutt13.Visible = False
        setpusbutt14.Visible = False
        setpusbutt15.Visible = False
        setpusbutt16.Visible = False
        setpusbutt17.Visible = False
        setpusbutt18.Visible = False
        setpusbutt19.Visible = False
        setpusbutt20.Visible = False
        setpusbutt21.Visible = False
        setpusbutt22.Visible = False
        setpusbutt23.Visible = False
        setpusbutt24.Visible = False
        setpusbutt25.Visible = False
        setpusbutt26.Visible = False
        setpusbutt27.Visible = False
        gesetbutt1.Visible = False
        gesetbutt2.Visible = False
        gesetbutt3.Visible = False
        gesetbutt4.Visible = False
        swbutt1.Visible = False
        swbutt2.Visible = False
        swbutt3.Visible = False
        swbutt4.Visible = False
        swbutt5.Visible = False
        swbutt6.Visible = False
        swbutt7.Visible = False
        swbutt8.Visible = False
        swbutt9.Visible = False
        swbutt10.Visible = False
        swbutt11.Visible = False
        swbutt12.Visible = False
        rya_f = False
        relayabutt.BackColor = Color.SkyBlue
        ryb_f = False
        relaybbutt.BackColor = Color.SkyBlue

        'watt's button
        wabut_f = False

        For Each sp As String In SerialPort.GetPortNames()
            cmbcom.Items.Add(sp)
        Next
        'cmbcom.Sorted = True  '排序
        cmbcom.SelectedIndex = 0 '第一個是預設選項

        Dim mBaudRate As Integer
        Dim mParity As IO.Ports.Parity
        Dim mDataBit As Integer
        Dim mStopbit As IO.Ports.StopBits
        Dim mPortName As String

        mPortName = cmbcom.SelectedItem.ToString   '欲開啟的通訊埠   
        mBaudRate = 9600   '通訊速度
        mParity = Parity.Odd '同位位元檢查設定
        mDataBit = 8    '資料位元設定值
        mStopbit = StopBits.One  '停止位元設定值
        '建立一個通訊埠物件
        RS232 = New IO.Ports.SerialPort(mPortName, mBaudRate, mParity, mDataBit, mStopbit)
        If Not RS232.IsOpen Then  '尚未開啟
            RS232.Open()  '開啟通訊埠
            Timer1.Interval = 100
            Timer1.Enabled = True
            Timer2.Interval = 400
            Timer2.Enabled = True
        End If
    End Sub

    Private Sub passwordbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles passwordbutt.Click
        caculbr = 1234
        caculbll = 0
        caculblr = 99999999
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        If caculbr = 1234 Then
            setpusbutt1.Visible = True
            setpusbutt2.Visible = True
            setpusbutt3.Visible = True
            setpusbutt4.Visible = True
            setpusbutt5.Visible = True
            setpusbutt6.Visible = True
            setpusbutt7.Visible = True
            setpusbutt8.Visible = True
            setpusbutt9.Visible = True
            setpusbutt10.Visible = True
            setpusbutt11.Visible = True
            setpusbutt12.Visible = True
            setpusbutt13.Visible = True
            setpusbutt14.Visible = True
            setpusbutt15.Visible = True
            setpusbutt16.Visible = True
            setpusbutt17.Visible = True
            setpusbutt18.Visible = True
            setpusbutt19.Visible = True
            setpusbutt20.Visible = True
            setpusbutt21.Visible = True
            setpusbutt22.Visible = True
            setpusbutt23.Visible = True
            setpusbutt24.Visible = True
            setpusbutt25.Visible = True
            setpusbutt26.Visible = True
            setpusbutt27.Visible = True
            gesetbutt1.Visible = True
            gesetbutt2.Visible = True
            gesetbutt3.Visible = True
            gesetbutt4.Visible = True
            swbutt1.Visible = True
            swbutt2.Visible = True
            swbutt3.Visible = True
            swbutt4.Visible = True
            swbutt5.Visible = True
            swbutt6.Visible = True
            swbutt7.Visible = True
            swbutt8.Visible = True
            swbutt9.Visible = True
            swbutt10.Visible = True
            swbutt11.Visible = True
            swbutt12.Visible = True
        Else
            setpusbutt1.Visible = False
            setpusbutt2.Visible = False
            setpusbutt3.Visible = False
            setpusbutt4.Visible = False
            setpusbutt5.Visible = False
            setpusbutt6.Visible = False
            setpusbutt7.Visible = False
            setpusbutt8.Visible = False
            setpusbutt9.Visible = False
            setpusbutt10.Visible = False
            setpusbutt11.Visible = False
            setpusbutt12.Visible = False
            setpusbutt13.Visible = False
            setpusbutt14.Visible = False
            setpusbutt15.Visible = False
            setpusbutt16.Visible = False
            setpusbutt17.Visible = False
            setpusbutt18.Visible = False
            setpusbutt19.Visible = False
            setpusbutt20.Visible = False
            setpusbutt21.Visible = False
            setpusbutt22.Visible = False
            setpusbutt23.Visible = False
            setpusbutt24.Visible = False
            setpusbutt25.Visible = False
            setpusbutt26.Visible = False
            setpusbutt27.Visible = False
            gesetbutt1.Visible = False
            gesetbutt2.Visible = False
            gesetbutt3.Visible = False
            gesetbutt4.Visible = False
            swbutt1.Visible = False
            swbutt2.Visible = False
            swbutt3.Visible = False
            swbutt4.Visible = False
            swbutt5.Visible = False
            swbutt6.Visible = False
            swbutt7.Visible = False
            swbutt8.Visible = False
            swbutt9.Visible = False
            swbutt10.Visible = False
            swbutt11.Visible = False
            swbutt12.Visible = False
        End If
    End Sub

    Private Sub setpusbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt1.Click
        caculbr = setpuslb1.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb1.Text = caculbr
        std(1) = caculbr Mod 256
        std(2) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt2.Click
        caculbr = (std(4) * 256) + std(3)
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb2.Text = caculbr
        std(3) = caculbr Mod 256
        std(4) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt3.Click
        caculbr = setpuslb3.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb3.Text = caculbr
        std(5) = caculbr Mod 256
        std(6) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt4.Click
        caculbr = setpuslb4.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb4.Text = caculbr
        std(7) = caculbr Mod 256
        std(8) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt5.Click
        caculbr = setpuslb5.Text
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb5.Text = caculbr
        std(9) = caculbr Mod 256
        std(10) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt6.Click
        caculbr = setpuslb6.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb6.Text = caculbr
        std(11) = caculbr Mod 256
        std(12) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt7.Click
        caculbr = setpuslb7.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb7.Text = caculbr
        std(13) = caculbr Mod 256
        std(14) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt8.Click
        caculbr = setpuslb8.Text
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb8.Text = caculbr
        std(15) = caculbr Mod 256
        std(16) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt9.Click
        caculbr = setpuslb9.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb9.Text = caculbr
        std(17) = caculbr Mod 256
        std(18) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt10.Click
        caculbr = setpuslb10.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb10.Text = caculbr
        std(19) = caculbr Mod 256
        std(20) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt11_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt11.Click
        caculbr = setpuslb11.Text
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb11.Text = caculbr
        std(21) = caculbr Mod 256
        std(22) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt12_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt12.Click
        caculbr = setpuslb12.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb12.Text = caculbr
        std(23) = caculbr Mod 256
        std(24) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt13_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt13.Click
        caculbr = setpuslb13.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb13.Text = caculbr
        std(25) = caculbr Mod 256
        std(26) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt14_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt14.Click
        caculbr = setpuslb14.Text
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb14.Text = caculbr
        std(27) = caculbr Mod 256
        std(28) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt15_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt15.Click
        caculbr = setpuslb15.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb15.Text = caculbr
        std(29) = caculbr Mod 256
        std(30) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt16_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt16.Click
        caculbr = setpuslb16.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb16.Text = caculbr
        std(31) = caculbr Mod 256
        std(32) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt17_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt17.Click
        caculbr = setpuslb17.Text
        caculbll = 26
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb17.Text = caculbr
        std(33) = caculbr Mod 256
        std(34) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt18_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt18.Click
        caculbr = setpuslb18.Text
        caculbll = 10
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb18.Text = caculbr
        std(35) = caculbr Mod 256
        std(36) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt19_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt19.Click
        caculbr = setpuslb19.Text
        caculbll = 1
        caculblr = 100
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb19.Text = caculbr
        std(37) = caculbr Mod 256
        std(38) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt20_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt20.Click
        caculbr = setpuslb20.Text
        caculbll = 1
        caculblr = 5000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb20.Text = caculbr
        std(39) = caculbr Mod 256
        std(40) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt21_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt21.Click
        caculbr = setpuslb21.Text
        caculbll = 1
        caculblr = 10000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb21.Text = caculbr
        std(41) = caculbr Mod 256
        std(42) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt22_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt22.Click
        caculbr = setpuslb22.Text
        caculbll = 100
        caculblr = 60000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb22.Text = caculbr
        std(43) = caculbr Mod 256
        std(44) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt23_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt23.Click
        caculbr = setpuslb23.Text
        caculbll = 1
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb23.Text = caculbr
        std(45) = caculbr Mod 256
        std(46) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt24_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt24.Click
        caculbr = setpuslb24.Text
        caculbll = 1
        caculblr = 120
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb24.Text = caculbr
        std(47) = caculbr Mod 256
        std(48) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt25_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt25.Click
        caculbr = setpuslb25.Text
        caculbll = 10
        caculblr = 100
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb25.Text = caculbr
        std(49) = caculbr Mod 256
        std(50) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt26_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt26.Click
        caculbr = setpuslb26.Text
        caculbll = 100
        caculblr = 10000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb26.Text = caculbr
        std(51) = caculbr Mod 256
        std(52) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub setpusbutt27_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt27.Click
        caculbr = setpuslb27.Text
        caculbll = 10
        caculblr = 150
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb27.Text = caculbr
        std(53) = caculbr Mod 256
        std(54) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt1.Click
        caculbr = gesetlb1.Text
        caculbll = 0
        caculblr = 300
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb1.Text = caculbr
        std(55) = caculbr Mod 256
        std(56) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt2.Click
        caculbr = gesetlb2.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb2.Text = caculbr
        std(57) = caculbr Mod 256
        std(58) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt3.Click
        caculbr = gesetlb3.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb3.Text = caculbr
        std(59) = caculbr Mod 256
        std(60) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt4.Click
        caculbr = gesetlb4.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb4.Text = caculbr
        std(61) = caculbr Mod 256
        std(62) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub swbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt1.Click
        caculbr = swmlb1.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb1.Text = caculbr
        watt(1) = caculbr Mod 256
        watt(2) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt2.Click
        caculbr = swmlb2.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb2.Text = caculbr
        watt(3) = caculbr Mod 256
        watt(4) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt3.Click
        caculbr = swmlb3.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb3.Text = caculbr
        watt(5) = caculbr Mod 256
        watt(6) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt4.Click
        caculbr = swmlb4.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb4.Text = caculbr
        watt(7) = caculbr Mod 256
        watt(8) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt5.Click
        caculbr = swmlb5.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb5.Text = caculbr
        watt(9) = caculbr Mod 256
        watt(10) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt6.Click
        caculbr = swmlb6.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb6.Text = caculbr
        watt(11) = caculbr Mod 256
        watt(12) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt7.Click
        caculbr = swmlb7.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb7.Text = caculbr
        watt(13) = caculbr Mod 256
        watt(14) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt8.Click
        caculbr = swmlb8.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb8.Text = caculbr
        watt(15) = caculbr Mod 256
        watt(16) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt9.Click
        caculbr = swmlb9.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb9.Text = caculbr
        watt(17) = caculbr Mod 256
        watt(18) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt10.Click
        caculbr = swmlb10.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb10.Text = caculbr
        watt(19) = caculbr Mod 256
        watt(20) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt11_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt11.Click
        caculbr = swmlb11.Text
        caculbll = 0
        caculblr = 4000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb11.Text = caculbr
        watt(21) = caculbr Mod 256
        watt(22) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub swbutt12_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt12.Click
        caculbr = swmlb12.Text
        caculbll = 1
        caculblr = 65535
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb12.Text = caculbr
        watt(23) = caculbr Mod 256
        watt(24) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub randpussetbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randpussetbutt.Click
        Dim f2 As setrandompus
        f2 = New setrandompus()
        f2.ShowDialog()
        srp_f = True
    End Sub

    Private Sub pusabbutt0_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt0.Click
        caculbr = setpuslb25.Text
        caculbll = 10
        caculblr = 100
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb25.Text = caculbr
        std(49) = caculbr Mod 256
        std(50) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub pusabbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt1.Click
        caculbr = setpuslb26.Text
        caculbll = 100
        caculblr = 10000
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb26.Text = caculbr
        std(51) = caculbr Mod 256
        std(52) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub pusabbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt2.Click
        caculbr = setpuslb27.Text
        caculbll = 10
        caculblr = 150
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb27.Text = caculbr
        std(53) = caculbr Mod 256
        std(54) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim i As Integer
        '********************************************************************************************
        If wabut_f = True Then      'send setwatt data out
            Dim chksumout As Integer
            Dim dataout() As Byte = {"1", "16", "32", "48", "64", "128", "77", "88", "99", "50", "56", "13", "20", "56", "89", "77", "11", "17", "33", "49", "65", "129", "78", "89", "100", "51", "57", "100"}  '0~27
            wabut_f = False
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 24
                wattyes(i) = watt(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 24
                dataout(i) = CByte(wattyes(i) And &HFF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(25) = CByte(radiout And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 25
                chksumout = chksumout + dataout(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(26) = CByte((chksumout Mod 256) And &HFF)
            dataout(27) = CByte(((chksumout \ 256) Mod 256) And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            Try
                RS232.Write(dataout, 0, 28)
            Catch ex As Exception
            End Try
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        End If
        '********************************************************************************************
        If srp_f = True Then       'send setrandompus data out
            Dim chksumout As Integer
            Dim dataout() As Byte = {"2", "16", "32", "48", "64", "128", "77", "88", "99", "50", "56", "13", "20", "56", "89", "77", "11", "17", "33", "49", "65", "129", "78", "89", "100", "51", "57", "16", "32", "48", "64", "128", "77", "16", "32", "48", "64", "128", "77"}  '0~38
            srp_f = False
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 36
                randompusyes(i) = randompus(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 36
                dataout(i) = CByte(randompusyes(i) And &HFF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 36
                chksumout = chksumout + dataout(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(37) = CByte((chksumout Mod 256) And &HFF)
            dataout(38) = CByte(((chksumout \ 256) Mod 256) And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            Try
                RS232.Write(dataout, 0, 39)
            Catch ex As Exception
            End Try
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        End If
        '********************************************************************************************
        If std_f = True Then       'send setrandompus data out
            Dim chksumout As Integer
            Dim dataout() As Byte = {"3", "16", "32", "48", "64", "128", "77", "88", "99", "50", "56", "13", "20", "56", "89", "77", "11", "17", "33", "49", "65", "129", "78", "89", "100", "51", "57", "16", "32", "48", "64", "128", "77", "16", "32", "48", "64", "128", "77", "32", "48", "64", "128", "77", "16", "32", "48", "64", "128", "77", "77", "16", "32", "48", "64", "128", "77", "82", "77", "16", "32", "48", "64", "128", "77", "82", "99", "128", "99"}  '0~68
            std_f = False
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 62
                stdyes(i) = std(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 62
                dataout(i) = CByte(stdyes(i) And &HFF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If (rya_f = True And ryb_f = True) = True Then
                ryaryb = 33
            ElseIf rya_f = True Then
                ryaryb = 11
            ElseIf ryb_f = True Then
                ryaryb = 22
            Else
                ryaryb = 0
            End If
            testlb145.Text = ryaryb
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(63) = CByte(pulse_cnt And &HFF)
            dataout(64) = CByte(pulse_mod And &HFF)
            dataout(65) = CByte(pulse_onoff And &HFF)
            dataout(66) = CByte(ryaryb And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 66
                chksumout = chksumout + dataout(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(67) = CByte((chksumout Mod 256) And &HFF)
            dataout(68) = CByte(((chksumout \ 256) Mod 256) And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            Try
                RS232.Write(dataout, 0, 69)
            Catch ex As Exception
            End Try
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        End If
            '********************************************************************************************
    End Sub

    Private Sub Timer2_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer2.Tick
        Dim InByte(), inbyte1(), inbyte_m0(53), inbyte_m1(29), inbyte_m2(201), inbyte_m3(9) As Byte, ReadCount, chacksum, i, chk0, chk1 As Integer
        If RS232.BytesToRead <= 0 Then Exit Sub '呼叫Read方法
        ReDim inbyte1(RS232.BytesToRead - 1)
        ReadCount = RS232.Read(inbyte1, 0, RS232.BytesToRead)
        '********************************************************************************************
        If inbyte1(0) = 1 Then
            point_cnt = 0
            mode = 0
        ElseIf inbyte1(0) = 3 Then
            point_cnt = 0
            mode = 1
        ElseIf inbyte1(0) = 5 Then
            point_cnt = 0
            mode = 2
        ElseIf inbyte1(0) = 7 Then
            point_cnt = 0
            mode = 3
        End If

        testlb1.Text = mode
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        If mode = 0 Then
            For i = 0 To (ReadCount - 1)
                inbyte_m0(point_cnt) = inbyte1(i)
                If point_cnt = 52 Then
                    Exit For
                Else
                    point_cnt = point_cnt + 1
                End If
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If point_cnt = 52 Then
                point_cnt = 0

                For i = 1 To 48
                    chacksum = chacksum + inbyte_m0(i)
                Next i
                inbyte_m0(49) = (CByte(inbyte_m0(50) And &HF)) * 16 + CByte(inbyte_m0(49) And &HF)
                inbyte_m0(50) = (CByte(inbyte_m0(52) And &HF)) * 16 + CByte(inbyte_m0(51) And &HF)

                chk0 = chacksum Mod 256
                chk1 = (chacksum \ 256) Mod 256

                If chk0 <> inbyte_m0(49) Then                 'it's for chksum
                    Exit Sub
                ElseIf chk1 <> inbyte_m0(50) Then
                    Exit Sub
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                ReDim InByte(23)

                For i = 0 To 23
                    InByte(i) = (CByte(inbyte_m0((i + 1) * 2) And &HF)) * 16 + CByte(inbyte_m0(((i + 1) * 2) - 1) And &HF)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swmlb1.Text = (InByte(1) * 256) + InByte(0)
                swmlb2.Text = (InByte(3) * 256) + InByte(2)
                swmlb3.Text = (InByte(5) * 256) + InByte(4)
                swmlb4.Text = (InByte(7) * 256) + InByte(6)
                swmlb5.Text = (InByte(9) * 256) + InByte(8)
                swmlb6.Text = (InByte(11) * 256) + InByte(10)
                swmlb7.Text = (InByte(13) * 256) + InByte(12)
                swmlb8.Text = (InByte(15) * 256) + InByte(14)
                swmlb9.Text = (InByte(17) * 256) + InByte(16)
                swmlb10.Text = (InByte(19) * 256) + InByte(18)
                swmlb11.Text = (InByte(21) * 256) + InByte(20)
                swmlb12.Text = (InByte(23) * 256) + InByte(22)
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                For i = 0 To 23             'move inbyte(0~23) to watt(1~24) to use
                    watt(i + 1) = InByte(i)
                Next i
            Else

            End If
            '********************************************************************************************
        ElseIf mode = 1 Then
            For i = 0 To (ReadCount - 1)
                inbyte_m1(point_cnt) = inbyte1(i)
                If point_cnt = 28 Then
                    Exit For
                Else
                    point_cnt = point_cnt + 1
                End If
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If point_cnt = 28 Then
                point_cnt = 0

                For i = 1 To 24
                    chacksum = chacksum + inbyte_m1(i)
                Next i
                inbyte_m1(25) = (CByte(inbyte_m1(26) And &HF)) * 16 + CByte(inbyte_m1(25) And &HF)
                inbyte_m1(26) = (CByte(inbyte_m1(28) And &HF)) * 16 + CByte(inbyte_m1(27) And &HF)

                chk0 = chacksum Mod 256
                chk1 = (chacksum \ 256) Mod 256

                If chk0 <> inbyte_m1(25) Then                 'it's for chksum
                    Exit Sub
                ElseIf chk1 <> inbyte_m1(26) Then
                    Exit Sub
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                ReDim InByte(11)

                For i = 0 To 11
                    InByte(i) = (CByte(inbyte_m1((i + 1) * 2) And &HF)) * 16 + CByte(inbyte_m1(((i + 1) * 2) - 1) And &HF)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swulb1.Text = (InByte(1) * 256) + InByte(0)       'inbyte(1~12) is value from 8051 catch ad data
                swulb2.Text = (InByte(1) * 256) + InByte(0)
                swulb3.Text = (InByte(3) * 256) + InByte(2)
                swulb4.Text = (InByte(3) * 256) + InByte(2)
                swulb5.Text = (InByte(5) * 256) + InByte(4)
                swulb6.Text = (InByte(5) * 256) + InByte(4)
                swulb7.Text = (InByte(7) * 256) + InByte(6)
                swulb8.Text = (InByte(7) * 256) + InByte(6)
                swulb9.Text = (InByte(9) * 256) + InByte(8)
                swulb10.Text = (InByte(9) * 256) + InByte(8)
                swulb11.Text = (InByte(11) * 256) + InByte(10)
                swulb12.Text = (InByte(11) * 256) + InByte(10)
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb1.Text = ((swulb1.Text - swmlb1.Text) * swmlb2.Text) \ 1024
                swdlb2.Text = swdlb1.Text
                If swdlb1.Text <= 0 Then
                    wattlb0.Text = 0
                Else
                    wattlb0.Text = swdlb1.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb3.Text = ((swulb3.Text - swmlb3.Text) * swmlb4.Text) \ 1024
                swdlb4.Text = swdlb3.Text
                If swdlb3.Text <= 0 Then
                    wattlb1.Text = 0
                Else
                    wattlb1.Text = swdlb3.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb5.Text = ((swulb5.Text - swmlb5.Text) * swmlb6.Text) \ 1024
                swdlb6.Text = swdlb5.Text
                If swdlb5.Text <= 0 Then
                    wattlb2.Text = 0
                Else
                    wattlb2.Text = swdlb5.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb7.Text = ((swulb7.Text - swmlb7.Text) * swmlb8.Text) \ 1024
                swdlb8.Text = swdlb7.Text
                If swdlb7.Text <= 0 Then
                    wattlb3.Text = 0
                Else
                    wattlb3.Text = swdlb7.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb9.Text = ((swulb9.Text - swmlb9.Text) * swmlb10.Text) \ 1024
                swdlb10.Text = swdlb9.Text
                If swdlb9.Text <= 0 Then
                    wattlb4.Text = 0
                Else
                    wattlb4.Text = swdlb9.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                swdlb11.Text = ((swulb11.Text - swmlb11.Text) * swmlb12.Text) \ 1024
                swdlb12.Text = swdlb11.Text
                If swdlb11.Text <= 0 Then
                    wattlb5.Text = 0
                Else
                    wattlb5.Text = swdlb11.Text
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                If wattlb0.Text > 999 Then
                    vswr0 = 999
                    vswr1 = wattlb1.Text
                Else
                    vswr0 = wattlb0.Text
                    vswr1 = wattlb1.Text
                End If
                If (vswr0 - vswr1) = 0 Then
                    wattlb6.Text = 0
                Else
                    wattlb6.Text = ((Math.Sqrt(vswr0 * vswr1)) * 2 + (vswr0 + vswr1) * 100) / (vswr0 - vswr1)
                End If
            End If
            '***********************************************************************************************
        ElseIf mode = 2 Then

            For i = 0 To (ReadCount - 1)
                inbyte_m2(point_cnt) = inbyte1(i)
                If point_cnt = 200 Then
                    Exit For
                Else
                    point_cnt = point_cnt + 1
                End If
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If point_cnt = 200 Then
                point_cnt = 0

                For i = 1 To 196
                    chacksum = chacksum + inbyte_m2(i)
                Next i

                inbyte_m2(197) = (CByte(inbyte_m2(198) And &HF)) * 16 + CByte(inbyte_m2(197) And &HF)
                inbyte_m2(198) = (CByte(inbyte_m2(200) And &HF)) * 16 + CByte(inbyte_m2(199) And &HF)

                chk0 = chacksum Mod 256
                chk1 = (chacksum \ 256) Mod 256

                If chk0 <> inbyte_m2(197) Then                 'it's for chksum
                    Exit Sub
                ElseIf chk1 <> inbyte_m2(198) Then
                    Exit Sub
                End If



                testlb20.Text = inbyte_m2(138)
                testlb21.Text = inbyte_m2(139)
                testlb22.Text = inbyte_m2(140)
                testlb23.Text = inbyte_m2(141)




                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                ReDim InByte(97)
                For i = 0 To 97
                    InByte(i) = (CByte(inbyte_m2((i + 1) * 2) And &HF)) * 16 + CByte(inbyte_m2(((i + 1) * 2) - 1) And &HF)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                For i = 0 To 35                 'move inbyte(1~36) to randompus data
                    randompusyes(i + 1) = InByte(i)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                For i = 1 To 62                 'move inbyte(37~98) to standardpus data
                    std(i) = InByte(i + 35)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


                testlb4.Text = InByte(68)
                testlb5.Text = InByte(69)


                setpuslb1.Text = (InByte(37) * 256) + InByte(36)            'show inbyte(36~89) to 27 lb
                setpuslb2.Text = (InByte(39) * 256) + InByte(38)
                setpuslb3.Text = (InByte(41) * 256) + InByte(40)
                setpuslb4.Text = (InByte(43) * 256) + InByte(42)
                setpuslb5.Text = (InByte(45) * 256) + InByte(44)
                setpuslb6.Text = (InByte(47) * 256) + InByte(46)
                setpuslb7.Text = (InByte(49) * 256) + InByte(48)
                setpuslb8.Text = (InByte(51) * 256) + InByte(50)
                setpuslb9.Text = (InByte(53) * 256) + InByte(52)
                setpuslb10.Text = (InByte(55) * 256) + InByte(54)
                setpuslb11.Text = (InByte(57) * 256) + InByte(56)
                setpuslb12.Text = (InByte(59) * 256) + InByte(58)
                setpuslb13.Text = (InByte(61) * 256) + InByte(60)
                setpuslb14.Text = (InByte(63) * 256) + InByte(62)
                setpuslb15.Text = (InByte(65) * 256) + InByte(64)
                setpuslb16.Text = (InByte(67) * 256) + InByte(66)
                setpuslb17.Text = (InByte(69) * 256) + InByte(68)
                setpuslb18.Text = (InByte(71) * 256) + InByte(70)
                setpuslb19.Text = (InByte(73) * 256) + InByte(72)
                setpuslb20.Text = (InByte(75) * 256) + InByte(74)
                setpuslb21.Text = (InByte(77) * 256) + InByte(76)
                setpuslb22.Text = (InByte(79) * 256) + InByte(78)
                setpuslb23.Text = (InByte(81) * 256) + InByte(80)
                setpuslb24.Text = (InByte(83) * 256) + InByte(82)
                setpuslb25.Text = (InByte(85) * 256) + InByte(84)
                setpuslb26.Text = (InByte(87) * 256) + InByte(86)
                setpuslb27.Text = (InByte(89) * 256) + InByte(88)
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(0) = ((InByte(37) * 256) + InByte(36)) / 10                     'width              '0
                If stdshow(0) = 0 Then
                    stdshow(0) = 1
                    stdshow(1) = ((InByte(39) * 256) + InByte(38)) / 10 + stdshow(0)    'cycle
                    stdshow(2) = ((InByte(41) * 256) + InByte(40)) / 10                 'volt
                    stdshow(3) = 10000000 / stdshow(1) / 10                             'frequency
                    stdshow(4) = ((stdshow(0) * 1000) / stdshow(1) / 10) \ 1            'duty
                Else
                    stdshow(1) = ((InByte(39) * 256) + InByte(38)) / 10 + stdshow(0)    'cycle
                    stdshow(2) = ((InByte(41) * 256) + InByte(40)) / 10                 'volt
                    stdshow(3) = 10000000 / stdshow(1) / 10                             'frequency
                    stdshow(4) = ((stdshow(0) * 1000) / stdshow(1) / 10) \ 1            'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(5) = ((InByte(43) * 256) + InByte(42)) / 10                     'width              '1
                If stdshow(5) = 0 Then
                    stdshow(5) = 1
                    stdshow(6) = ((InByte(45) * 256) + InByte(44)) / 10 + stdshow(5)    'cycle
                    stdshow(7) = ((InByte(47) * 256) + InByte(46)) / 10                 'volt
                    stdshow(8) = 10000000 / stdshow(6) / 10                             'frequency
                    stdshow(9) = ((stdshow(5) * 1000) / stdshow(6) / 10) \ 1            'duty
                Else
                    stdshow(6) = ((InByte(45) * 256) + InByte(44)) / 10 + stdshow(5)    'cycle
                    stdshow(7) = ((InByte(47) * 256) + InByte(46)) / 10                 'volt
                    stdshow(8) = 10000000 / stdshow(6) / 10                             'frequency
                    stdshow(9) = ((stdshow(5) * 1000) / stdshow(6) / 10) \ 1            'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(10) = ((InByte(49) * 256) + InByte(48)) / 10                     'width             '2
                If stdshow(10) = 0 Then
                    stdshow(10) = 1
                    stdshow(11) = ((InByte(51) * 256) + InByte(50)) / 10 + stdshow(10)   'cycle
                    stdshow(12) = ((InByte(53) * 256) + InByte(52)) / 10                 'volt
                    stdshow(13) = 10000000 / stdshow(11) / 10                            'frequency
                    stdshow(14) = ((stdshow(10) * 1000) / stdshow(11) / 10) \ 1          'duty
                Else
                    stdshow(11) = ((InByte(51) * 256) + InByte(50)) / 10 + stdshow(10)   'cycle
                    stdshow(12) = ((InByte(53) * 256) + InByte(52)) / 10                 'volt
                    stdshow(13) = 10000000 / stdshow(11) / 10                            'frequency
                    stdshow(14) = ((stdshow(10) * 1000) / stdshow(11) / 10) \ 1          'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(15) = ((InByte(55) * 256) + InByte(54)) / 10                     'width             '3
                If stdshow(15) = 0 Then
                    stdshow(15) = 1
                    stdshow(16) = ((InByte(57) * 256) + InByte(56)) / 10 + stdshow(15)   'cycle
                    stdshow(17) = ((InByte(59) * 256) + InByte(58)) / 10                 'volt
                    stdshow(18) = 10000000 / stdshow(16) / 10                            'frequency
                    stdshow(19) = ((stdshow(15) * 1000) / stdshow(16) / 10) \ 1          'duty
                Else
                    stdshow(16) = ((InByte(57) * 256) + InByte(56)) / 10 + stdshow(15)   'cycle
                    stdshow(17) = ((InByte(59) * 256) + InByte(58)) / 10                 'volt
                    stdshow(18) = 10000000 / stdshow(16) / 10                            'frequency
                    stdshow(19) = ((stdshow(15) * 1000) / stdshow(16) / 10) \ 1          'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(20) = ((InByte(61) * 256) + InByte(60)) / 10                     'width             '4
                If stdshow(20) = 0 Then
                    stdshow(20) = 1
                    stdshow(21) = ((InByte(63) * 256) + InByte(62)) / 10 + stdshow(20)   'cycle
                    stdshow(22) = ((InByte(65) * 256) + InByte(64)) / 10                 'volt
                    stdshow(23) = 10000000 / stdshow(21) / 10                            'frequency
                    stdshow(24) = ((stdshow(20) * 1000) / stdshow(21) / 10) \ 1          'duty
                Else
                    stdshow(21) = ((InByte(63) * 256) + InByte(62)) / 10 + stdshow(20)   'cycle
                    stdshow(22) = ((InByte(65) * 256) + InByte(64)) / 10                 'volt
                    stdshow(23) = 10000000 / stdshow(21) / 10                            'frequency
                    stdshow(24) = ((stdshow(20) * 1000) / stdshow(21) / 10) \ 1          'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(25) = ((InByte(67) * 256) + InByte(66)) / 10                     'width             '5
                If stdshow(25) = 0 Then
                    stdshow(25) = 1
                    stdshow(26) = ((InByte(69) * 256) + InByte(68)) / 10 + stdshow(25)   'cycle
                    stdshow(27) = ((InByte(71) * 256) + InByte(70)) / 10                 'volt
                    stdshow(28) = 10000000 / stdshow(26) / 10                            'frequency
                    stdshow(29) = ((stdshow(25) * 1000) / stdshow(26) / 10) \ 1          'duty
                Else
                    stdshow(26) = ((InByte(69) * 256) + InByte(68)) / 10 + stdshow(25)   'cycle
                    stdshow(27) = ((InByte(71) * 256) + InByte(70)) / 10                 'volt
                    stdshow(28) = 10000000 / stdshow(26) / 10                            'frequency
                    stdshow(29) = ((stdshow(25) * 1000) / stdshow(26) / 10) \ 1          'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                stdshow(30) = ((InByte(85) * 256) + InByte(84)) / 10                     'width             'turn
                If stdshow(30) = 0 Then
                    stdshow(30) = 1
                    stdshow(31) = ((InByte(87) * 256) + InByte(86)) / 10 + stdshow(30)   'cycle
                    stdshow(32) = ((InByte(89) * 256) + InByte(88)) / 10                 'volt
                    stdshow(33) = 10000000 / stdshow(31) / 10                            'frequency
                    stdshow(34) = ((stdshow(30) * 1000) / stdshow(31) / 10) \ 1          'duty
                Else
                    stdshow(31) = ((InByte(87) * 256) + InByte(86)) / 10 + stdshow(30)   'cycle
                    stdshow(32) = ((InByte(89) * 256) + InByte(88)) / 10                 'volt
                    stdshow(33) = 10000000 / stdshow(31) / 10                            'frequency
                    stdshow(34) = ((stdshow(30) * 1000) / stdshow(31) / 10) \ 1          'duty
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                gesetlb1.Text = (InByte(91) * 256) + InByte(90)                               'first setup voule
                gesetlb2.Text = (InByte(93) * 256) + InByte(92)
                gesetlb3.Text = (InByte(95) * 256) + InByte(94)

                'If radi_cnt = 50 Then
                'If gesetlb3.Text < swmlb1.Text Then
                'radiout = 12
                'wabut_f = True
                'Else
                'radiout = 2
                'wabut_f = True
                'End If
                'Else
                'radi_cnt = radi_cnt + 1
                'End If
                gesetlb4.Text = (InByte(97) * 256) + InByte(96)

            End If
            '***************************************************************************************************
        ElseIf mode = 3 Then
            For i = 0 To (ReadCount - 1)
                inbyte_m3(point_cnt) = inbyte1(i)
                If point_cnt = 8 Then
                    Exit For
                Else
                    point_cnt = point_cnt + 1
                End If
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If point_cnt = 8 Then
                point_cnt = 0

                For i = 1 To 4
                    chacksum = chacksum + inbyte_m3(i)
                Next i
                inbyte_m3(5) = (CByte(inbyte_m3(6) And &HF)) * 16 + CByte(inbyte_m3(5) And &HF)
                inbyte_m3(6) = (CByte(inbyte_m3(8) And &HF)) * 16 + CByte(inbyte_m3(7) And &HF)

                chk0 = chacksum Mod 256
                chk1 = (chacksum \ 256) Mod 256

                If chk0 <> inbyte_m3(5) Then                 'it's for chksum
                    Exit Sub
                ElseIf chk1 <> inbyte_m3(6) Then
                    Exit Sub
                End If
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                ReDim InByte(1)
                For i = 0 To 1
                    InByte(i) = (CByte(inbyte_m3((i + 1) * 2) And &HF)) * 16 + CByte(inbyte_m3(((i + 1) * 2) - 1) And &HF)
                Next i
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


                testlb17.Text = InByte(0)
                testlb18.Text = InByte(1)




                If InByte(0) = 6 Or InByte(0) = 7 Then
                    puslb0.Text = 1                                  '8051 pulse_cnt
                Else
                    puslb0.Text = InByte(1) + 1
                End If
                pulse_cnt = InByte(0)
                pulse_mod = InByte(1)
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                If InByte(0) = 6 Or InByte(0) = 7 Then
                    puslb0.Text = 1                                  '8051 pulse_cnt
                Else
                    puslb0.Text = InByte(0) + 1
                End If

                puslb1.Text = stdshow(0)
                puslb2.Text = stdshow(1)
                puslb3.Text = stdshow(2)
                puslb4.Text = stdshow(3)
                puslb5.Text = stdshow(4)
                randombutt1.BackColor = Color.Red
                randombutt2.BackColor = Color.LimeGreen
                randombutt3.BackColor = Color.LimeGreen
                randombutt4.BackColor = Color.LimeGreen
                randombutt5.BackColor = Color.LimeGreen
                randombutt6.BackColor = Color.LimeGreen                      '8051 pulse_cnt
                ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                Select Case InByte(0)                 'incourding to pulse_cnt to show on table
                    Case 0
                        puslb1.Text = stdshow(0)
                        puslb2.Text = stdshow(1)
                        puslb3.Text = stdshow(2)
                        puslb4.Text = stdshow(3)
                        puslb5.Text = stdshow(4)
                        randombutt1.BackColor = Color.Red
                        randombutt2.BackColor = Color.LimeGreen
                        randombutt3.BackColor = Color.LimeGreen
                        randombutt4.BackColor = Color.LimeGreen
                        randombutt5.BackColor = Color.LimeGreen
                        randombutt6.BackColor = Color.LimeGreen
                        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                    Case 1
                        puslb1.Text = stdshow(5)
                        puslb2.Text = stdshow(6)
                        puslb3.Text = stdshow(7)
                        puslb4.Text = stdshow(8)
                        puslb5.Text = stdshow(9)
                        randombutt1.BackColor = Color.LimeGreen
                        randombutt2.BackColor = Color.Red
                        randombutt3.BackColor = Color.LimeGreen
                        randombutt4.BackColor = Color.LimeGreen
                        randombutt5.BackColor = Color.LimeGreen
                        randombutt6.BackColor = Color.LimeGreen
                        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                    Case 2
                        puslb1.Text = stdshow(10)
                        puslb2.Text = stdshow(11)
                        puslb3.Text = stdshow(12)
                        puslb4.Text = stdshow(13)
                        puslb5.Text = stdshow(14)
                        randombutt1.BackColor = Color.LimeGreen
                        randombutt2.BackColor = Color.LimeGreen
                        randombutt3.BackColor = Color.Red
                        randombutt4.BackColor = Color.LimeGreen
                        randombutt5.BackColor = Color.LimeGreen
                        randombutt6.BackColor = Color.LimeGreen
                        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                    Case 3
                        puslb1.Text = stdshow(15)
                        puslb2.Text = stdshow(16)
                        puslb3.Text = stdshow(17)
                        puslb4.Text = stdshow(18)
                        puslb5.Text = stdshow(19)
                        randombutt1.BackColor = Color.LimeGreen
                        randombutt2.BackColor = Color.LimeGreen
                        randombutt3.BackColor = Color.LimeGreen
                        randombutt4.BackColor = Color.Red
                        randombutt5.BackColor = Color.LimeGreen
                        randombutt6.BackColor = Color.LimeGreen
                        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                    Case 4
                        puslb1.Text = stdshow(20)
                        puslb2.Text = stdshow(21)
                        puslb3.Text = stdshow(22)
                        puslb4.Text = stdshow(23)
                        puslb5.Text = stdshow(24)
                        randombutt1.BackColor = Color.LimeGreen
                        randombutt2.BackColor = Color.LimeGreen
                        randombutt3.BackColor = Color.LimeGreen
                        randombutt4.BackColor = Color.LimeGreen
                        randombutt5.BackColor = Color.Red
                        randombutt6.BackColor = Color.LimeGreen
                        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                    Case 5
                        puslb1.Text = stdshow(25)
                        puslb2.Text = stdshow(26)
                        puslb3.Text = stdshow(27)
                        puslb4.Text = stdshow(28)
                        puslb5.Text = stdshow(29)
                        randombutt1.BackColor = Color.LimeGreen
                        randombutt2.BackColor = Color.LimeGreen
                        randombutt3.BackColor = Color.LimeGreen
                        randombutt4.BackColor = Color.LimeGreen
                        randombutt5.BackColor = Color.LimeGreen
                        randombutt6.BackColor = Color.Red
                End Select
                '********************************************************************************************
            End If
            pusablb0.Text = stdshow(30)
            pusablb1.Text = stdshow(31)
            pusablb2.Text = stdshow(32)
            pusablb3.Text = stdshow(33)
            pusablb4.Text = stdshow(34)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            Exit Sub
        End If
            '********************************************************************************************
    End Sub

    Private Sub randombutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt1.Click
        If butt1_f = False Then
            butt1_f = True
            butt2_f = False
            butt3_f = False
            butt4_f = False
            butt5_f = False
            butt6_f = False
        End If
        If butt1_f = True Then
            randombutt1.BackColor = Color.Red
            randombutt2.BackColor = Color.LimeGreen
            randombutt3.BackColor = Color.LimeGreen
            randombutt4.BackColor = Color.LimeGreen
            randombutt5.BackColor = Color.LimeGreen
            randombutt6.BackColor = Color.LimeGreen
        End If
        pulse_mod = 0
        pulse_cnt = 0
        std_f = True
    End Sub



    Private Sub randombutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt2.Click
        If butt2_f = False Then
            butt1_f = False
            butt2_f = True
            butt3_f = False
            butt4_f = False
            butt5_f = False
            butt6_f = False
        End If
        If butt2_f = True Then
            randombutt1.BackColor = Color.LimeGreen
            randombutt2.BackColor = Color.Red
            randombutt3.BackColor = Color.LimeGreen
            randombutt4.BackColor = Color.LimeGreen
            randombutt5.BackColor = Color.LimeGreen
            randombutt6.BackColor = Color.LimeGreen
        End If
        pulse_mod = 0
        pulse_cnt = 1
        std_f = True
    End Sub

    Private Sub randombutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt3.Click
        If butt3_f = False Then
            butt1_f = False
            butt2_f = False
            butt3_f = True
            butt4_f = False
            butt5_f = False
            butt6_f = False
        End If
        If butt3_f = True Then
            randombutt1.BackColor = Color.LimeGreen
            randombutt2.BackColor = Color.LimeGreen
            randombutt3.BackColor = Color.Red
            randombutt4.BackColor = Color.LimeGreen
            randombutt5.BackColor = Color.LimeGreen
            randombutt6.BackColor = Color.LimeGreen
        End If
        pulse_mod = 0
        pulse_cnt = 2
        std_f = True
    End Sub

    Private Sub randombutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt4.Click
        If butt4_f = False Then
            butt1_f = False
            butt2_f = False
            butt3_f = False
            butt4_f = True
            butt5_f = False
            butt6_f = False
        End If
        If butt4_f = True Then
            randombutt1.BackColor = Color.LimeGreen
            randombutt2.BackColor = Color.LimeGreen
            randombutt3.BackColor = Color.LimeGreen
            randombutt4.BackColor = Color.Red
            randombutt5.BackColor = Color.LimeGreen
            randombutt6.BackColor = Color.LimeGreen
        End If
        pulse_mod = 0
        pulse_cnt = 3
        std_f = True
    End Sub

    Private Sub randombutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt5.Click
        If butt5_f = False Then
            butt1_f = False
            butt2_f = False
            butt3_f = False
            butt4_f = False
            butt5_f = True
            butt6_f = False
        End If
        If butt5_f = True Then
            randombutt1.BackColor = Color.LimeGreen
            randombutt2.BackColor = Color.LimeGreen
            randombutt3.BackColor = Color.LimeGreen
            randombutt4.BackColor = Color.LimeGreen
            randombutt5.BackColor = Color.Red
            randombutt6.BackColor = Color.LimeGreen
        End If
        pulse_mod = 0
        pulse_cnt = 4
        std_f = True
    End Sub

    Private Sub randombutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randombutt6.Click
        If butt6_f = False Then
            butt1_f = False
            butt2_f = False
            butt3_f = False
            butt4_f = False
            butt5_f = False
            butt6_f = True
        End If
        If butt6_f = True Then
            randombutt1.BackColor = Color.LimeGreen
            randombutt2.BackColor = Color.LimeGreen
            randombutt3.BackColor = Color.LimeGreen
            randombutt4.BackColor = Color.LimeGreen
            randombutt5.BackColor = Color.LimeGreen
            randombutt6.BackColor = Color.Red
        End If
        pulse_mod = 0
        pulse_cnt = 5
        std_f = True
    End Sub

    Private Sub pusonbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusonbutt.Click
        pulse_mod = 0
        pulse_onoff = 73
        std_f = True
    End Sub

    Private Sub pusabonbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabonbutt.Click
        pulse_mod = 1
        pulse_cnt = 6
        pulse_onoff = 73
        std_f = True
    End Sub

    Private Sub randpusonbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randpusonbutt.Click
        pulse_mod = 2
        pulse_cnt = 7
        pulse_onoff = 73
        std_f = True
    End Sub

    Private Sub pusoffbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusoffbutt.Click
        pulse_onoff = 0
        std_f = True
    End Sub

    Private Sub pusaboffbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusaboffbutt.Click
        pulse_onoff = 0
        std_f = True
    End Sub

    Private Sub randpusoffbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randpusoffbutt.Click
        pulse_onoff = 0
        std_f = True
    End Sub

    Private Sub relayabutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles relayabutt.Click
        If rya_f = True Then
            rya_f = False
            relayabutt.BackColor = Color.SkyBlue
        ElseIf rya_f = False Then
            rya_f = True
            relayabutt.BackColor = Color.LightCoral
        End If
        std_f = True
    End Sub

    Private Sub relaybbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles relaybbutt.Click
        If ryb_f = True Then
            ryb_f = False
            relaybbutt.BackColor = Color.SkyBlue
        ElseIf ryb_f = False Then
            ryb_f = True
            relaybbutt.BackColor = Color.LightCoral
        End If
        std_f = True
    End Sub

End Class
