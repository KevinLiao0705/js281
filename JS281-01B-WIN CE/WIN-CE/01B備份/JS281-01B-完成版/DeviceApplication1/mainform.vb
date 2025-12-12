Imports System.IO.Ports
Imports System.Text

Public Class mainform
    Dim RS232 As SerialPort
    Private Sub mainform_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        chacksum = 0

        'all set button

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
            Timer1.Interval = 10
            Timer1.Enabled = True
            Timer2.Interval = 10
            Timer2.Enabled = True
            Timer2.Interval = 1000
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
            Dim f2 As setupform
            f2 = New setupform()
            f2.ShowDialog()
        Else

        End If
    End Sub

    Private Sub randpussetbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles randpussetbutt.Click
        Dim f2 As setrandompus
        f2 = New setrandompus()
        f2.ShowDialog()
        srp_f = True
    End Sub

    Private Sub pusabbutt0_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt0.Click
        caculbr = setpus(25)
        caculbll = setpus(19)
        caculblr = setpus(20)
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpus(25) = caculbr
        std(49) = caculbr Mod 256
        std(50) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub pusabbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt1.Click
        caculbr = setpus(26)
        caculbll = setpus(21)
        caculblr = setpus(22)
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpus(26) = caculbr
        std(51) = caculbr Mod 256
        std(52) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub pusabbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusabbutt2.Click
        caculbr = setpus(27)
        caculbll = setpus(23)
        caculblr = setpus(24)
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpus(27) = caculbr
        std(53) = caculbr Mod 256
        std(54) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim i As Integer
        '********************************************************************************************
        If wabut_f = True Then      'send setwatt data out
            Dim chksumout As Integer
            Dim dataout() As Byte = {"1", "16", "32", "48", "64", "128", "77", "88", "99", "50", "56", "13", "20", "56", "89", "77", "11", "17", "33", "49", "65", "129", "78", "89", "100", "51", "57", "100", "57"}  '0~28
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
            If geset(3) < swm(1) Then
                radiout = 12
            Else
                radiout = 2
            End If
            dataout(25) = CByte(radiout And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            vswrlowb = wattlb6.Text Mod 256
            vswrhighb = (wattlb6.Text \ 256) Mod 256
            If vswrhighb > 0 Then
                vswrout = 33
            ElseIf (vswrlowb - geset(4)) > 0 Then
                vswrout = 33
            Else
                vswrout = 3
            End If
            dataout(26) = CByte(vswrout And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 26
                chksumout = chksumout + dataout(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            dataout(27) = CByte((chksumout Mod 256) And &HFF)
            dataout(28) = CByte(((chksumout \ 256) Mod 256) And &HFF)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            Try
                RS232.Write(dataout, 0, 29)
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
        Dim k, rxcnt As Integer
        If RS232.BytesToRead <= 0 Then Exit Sub '呼叫Read方法
        ReDim inbyte1(RS232.BytesToRead - 1)
        rxcnt = RS232.Read(inbyte1, 0, RS232.BytesToRead)

        testlb33.Text = rxcnt

        For k = 0 To (rxcnt - 1)

            If (inbyte1(k) = 1) Or (inbyte1(k) = 3) Or (inbyte1(k) = 5) Or (inbyte1(k) = 7) Then
                If inbyte1(k) = 1 Then
                    point_cnt = 0
                    mode = 0
                ElseIf inbyte1(k) = 3 Then
                    point_cnt = 0
                    mode = 1
                ElseIf inbyte1(k) = 5 Then
                    point_cnt = 0
                    mode = 2
                ElseIf inbyte1(k) = 7 Then
                    point_cnt = 0
                    mode = 3
                Else

                End If
            Else
                If mode = 0 Then
                    inbyte_m0(point_cnt) = inbyte1(k)
                    If point_cnt = 51 Then
                        Call rs232_fun()
                    Else
                        point_cnt = point_cnt + 1
                    End If
                    '*******************************************************************************
                ElseIf mode = 1 Then
                    inbyte_m1(point_cnt) = inbyte1(k)
                    If point_cnt = 27 Then
                        Call rs232_fun()
                    Else
                        point_cnt = point_cnt + 1
                    End If
                    '*******************************************************************************
                ElseIf mode = 2 Then
                    inbyte_m2(point_cnt) = inbyte1(k)
                    If point_cnt = 199 Then
                        Call rs232_fun()
                    Else
                        point_cnt = point_cnt + 1
                    End If
                    '*******************************************************************************
                ElseIf mode = 3 Then
                    inbyte_m3(point_cnt) = inbyte1(k)
                    If point_cnt = 7 Then
                        Call rs232_fun()
                    Else
                        point_cnt = point_cnt + 1
                    End If
                End If
                '******************************************************************************
            End If
        Next k
    End Sub
    Private Sub rs232_fun()
        Dim i As Integer
        If point_cnt = 51 Then
            point_cnt = 0
            chacksum = 0
            For i = 0 To 47
                chacksum = chacksum + inbyte_m0(i)
            Next i

            inbyte_m0(48) = (CByte(inbyte_m0(49) And &HF)) * 16 + CByte(inbyte_m0(48) And &HF)
            inbyte_m0(49) = (CByte(inbyte_m0(51) And &HF)) * 16 + CByte(inbyte_m0(50) And &HF)

            chk0 = chacksum Mod 256
            chk1 = (chacksum \ 256) Mod 256

            If chk0 <> inbyte_m0(48) Then                 'it's for chksum
                Exit Sub
            ElseIf chk1 <> inbyte_m0(49) Then
                Exit Sub
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            ReDim InByte(23)

            For i = 0 To 23
                InByte(i) = (CByte(inbyte_m0((i * 2) + 1) And &HF)) * 16 + CByte(inbyte_m0(i * 2) And &HF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swm(1) = (InByte(1) * 256) + InByte(0)          '8051 ad data
            swm(2) = (InByte(3) * 256) + InByte(2)
            swm(3) = (InByte(5) * 256) + InByte(4)
            swm(4) = (InByte(7) * 256) + InByte(6)
            swm(5) = (InByte(9) * 256) + InByte(8)
            swm(6) = (InByte(11) * 256) + InByte(10)
            swm(7) = (InByte(13) * 256) + InByte(12)
            swm(8) = (InByte(15) * 256) + InByte(14)
            swm(9) = (InByte(17) * 256) + InByte(16)
            swm(10) = (InByte(19) * 256) + InByte(18)
            swm(11) = (InByte(21) * 256) + InByte(20)
            swm(12) = (InByte(23) * 256) + InByte(22)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 0 To 23             'move inbyte(0~23) to watt(1~24) to use
                watt(i + 1) = InByte(i)
            Next i
            '000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
        ElseIf point_cnt = 27 Then
            point_cnt = 0
            chacksum = 0
            For i = 0 To 23
                chacksum = chacksum + inbyte_m1(i)
            Next i
            inbyte_m1(24) = (CByte(inbyte_m1(25) And &HF)) * 16 + CByte(inbyte_m1(24) And &HF)
            inbyte_m1(25) = (CByte(inbyte_m1(27) And &HF)) * 16 + CByte(inbyte_m1(26) And &HF)

            chk0 = chacksum Mod 256
            chk1 = (chacksum \ 256) Mod 256

            If chk0 <> inbyte_m1(24) Then                 'it's for chksum
                Exit Sub
            ElseIf chk1 <> inbyte_m1(25) Then
                Exit Sub
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            ReDim InByte(11)

            For i = 0 To 11
                InByte(i) = (CByte(inbyte_m1((i * 2) + 1) And &HF)) * 16 + CByte(inbyte_m1(i * 2) And &HF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swu(1) = (InByte(1) * 256) + InByte(0)       'inbyte(1~12) is value from 8051 catch ad data
            swu(2) = (InByte(1) * 256) + InByte(0)
            swu(3) = (InByte(3) * 256) + InByte(2)
            swu(4) = (InByte(3) * 256) + InByte(2)
            swu(5) = (InByte(5) * 256) + InByte(4)
            swu(6) = (InByte(5) * 256) + InByte(4)
            swu(7) = (InByte(7) * 256) + InByte(6)
            swu(8) = (InByte(7) * 256) + InByte(6)
            swu(9) = (InByte(9) * 256) + InByte(8)
            swu(10) = (InByte(9) * 256) + InByte(8)
            swu(11) = (InByte(11) * 256) + InByte(10)
            swu(12) = (InByte(11) * 256) + InByte(10)
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            If ((swu(1) - swm(1)) * swm(2)) <= 0 Then
                swd(1) = 0
            Else
                swd(1) = ((swu(1) - swm(1)) * swm(2)) \ 1024
            End If
            swd(2) = swd(1)
            If swd(1) <= 0 Then
                wattlb0.Text = 0
            Else
                wattlb0.Text = swd(1)
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swd(3) = ((swu(3) - swm(3)) * swm(4)) \ 1024
            swd(4) = swd(3)
            If swd(3) <= 0 Then
                wattlb1.Text = 0
            Else
                wattlb1.Text = swd(3)
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swd(5) = ((swu(5) - swm(5)) * swm(6)) \ 1024
            swd(6) = swd(5)
            If swd(5) <= 0 Then
                wattlb2.Text = 0
            Else
                wattlb2.Text = swd(5)
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swd(7) = ((swu(7) - swm(7)) * swm(8)) \ 1024
            swd(8) = swd(7)
            If swd(7) <= 0 Then
                wattlb3.Text = 0
            Else
                wattlb3.Text = swd(7)
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swd(9) = ((swu(9) - swm(9)) * swm(10)) \ 1024
            swd(10) = swd(9)
            If swd(9) <= 0 Then
                wattlb4.Text = 0
            Else
                wattlb4.Text = swd(9)
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            swd(11) = ((swu(11) - swm(11)) * swm(12)) \ 1024
            swd(12) = swd(11)
            If swd(11) <= 0 Then
                wattlb5.Text = 0
            Else
                wattlb5.Text = swd(11)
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
            '11111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111
        ElseIf point_cnt = 199 Then
            point_cnt = 0
            chacksum = 0
            For i = 0 To 195
                chacksum = chacksum + inbyte_m2(i)
            Next i

            inbyte_m2(196) = (CByte(inbyte_m2(197) And &HF)) * 16 + CByte(inbyte_m2(196) And &HF)
            inbyte_m2(197) = (CByte(inbyte_m2(199) And &HF)) * 16 + CByte(inbyte_m2(198) And &HF)

            chk0 = chacksum Mod 256
            chk1 = (chacksum \ 256) Mod 256

            If chk0 <> inbyte_m2(196) Then                 'it's for chksum
                Exit Sub
            ElseIf chk1 <> inbyte_m2(197) Then
                Exit Sub
            End If


            testlb49.Text = inbyte_m2(72)
            testlb50.Text = inbyte_m2(73)
            testlb51.Text = inbyte_m2(74)
            testlb52.Text = inbyte_m2(75)



            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            ReDim InByte(97)
            For i = 0 To 97
                InByte(i) = (CByte(inbyte_m2((i * 2) + 1) And &HF)) * 16 + CByte(inbyte_m2(i * 2) And &HF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 0 To 35                 'move inbyte(1~36) to randompus data
                randompus(i + 1) = InByte(i)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            For i = 1 To 62                 'move inbyte(37~98) to standardpus data
                std(i) = InByte(i + 35)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            setpus(1) = (InByte(37) * 256) + InByte(36)            'show inbyte(36~89) to 27 lb
            setpus(2) = (InByte(39) * 256) + InByte(38)
            setpus(3) = (InByte(41) * 256) + InByte(40)
            setpus(4) = (InByte(43) * 256) + InByte(42)
            setpus(5) = (InByte(45) * 256) + InByte(44)
            setpus(6) = (InByte(47) * 256) + InByte(46)
            setpus(7) = (InByte(49) * 256) + InByte(48)
            setpus(8) = (InByte(51) * 256) + InByte(50)
            setpus(9) = (InByte(53) * 256) + InByte(52)
            setpus(10) = (InByte(55) * 256) + InByte(54)
            setpus(11) = (InByte(57) * 256) + InByte(56)
            setpus(12) = (InByte(59) * 256) + InByte(58)
            setpus(13) = (InByte(61) * 256) + InByte(60)
            setpus(14) = (InByte(63) * 256) + InByte(62)
            setpus(15) = (InByte(65) * 256) + InByte(64)
            setpus(16) = (InByte(67) * 256) + InByte(66)
            setpus(17) = (InByte(69) * 256) + InByte(68)
            setpus(18) = (InByte(71) * 256) + InByte(70)
            setpus(19) = (InByte(73) * 256) + InByte(72)
            setpus(20) = (InByte(75) * 256) + InByte(74)
            setpus(21) = (InByte(77) * 256) + InByte(76)
            setpus(22) = (InByte(79) * 256) + InByte(78)
            setpus(23) = (InByte(81) * 256) + InByte(80)
            setpus(24) = (InByte(83) * 256) + InByte(82)
            setpus(25) = (InByte(85) * 256) + InByte(84)
            setpus(26) = (InByte(87) * 256) + InByte(86)
            setpus(27) = (InByte(89) * 256) + InByte(88)

            testlb1.Text = setpus(1)
            testlb2.Text = setpus(2)
            testlb3.Text = setpus(3)
            testlb4.Text = setpus(4)
            testlb5.Text = setpus(5)
            testlb6.Text = setpus(6)
            testlb7.Text = setpus(7)
            testlb8.Text = setpus(8)
            testlb9.Text = setpus(9)
            testlb10.Text = setpus(10)
            testlb11.Text = setpus(11)
            testlb12.Text = setpus(12)
            testlb13.Text = setpus(13)
            testlb14.Text = setpus(14)
            testlb15.Text = setpus(15)
            testlb16.Text = setpus(16)
            testlb17.Text = setpus(17)
            testlb18.Text = setpus(18)
            testlb19.Text = setpus(19)
            testlb20.Text = setpus(20)
            testlb21.Text = setpus(21)
            testlb22.Text = setpus(22)
            testlb23.Text = setpus(23)
            testlb24.Text = setpus(24)
            testlb25.Text = setpus(25)
            testlb26.Text = setpus(26)
            testlb27.Text = setpus(27)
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
            geset(1) = (InByte(91) * 256) + InByte(90)                               'first setup voule
            geset(2) = (InByte(93) * 256) + InByte(92)
            geset(3) = (InByte(95) * 256) + InByte(94)
            geset(4) = (InByte(97) * 256) + InByte(96)
            '222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222
        ElseIf point_cnt = 7 Then
            point_cnt = 0
            chacksum = 0
            For i = 0 To 3
                chacksum = chacksum + inbyte_m3(i)
            Next i
            inbyte_m3(4) = (CByte(inbyte_m3(5) And &HF)) * 16 + CByte(inbyte_m3(4) And &HF)
            inbyte_m3(5) = (CByte(inbyte_m3(7) And &HF)) * 16 + CByte(inbyte_m3(6) And &HF)

            chk0 = chacksum Mod 256
            chk1 = (chacksum \ 256) Mod 256

            If chk0 <> inbyte_m3(4) Then                 'it's for chksum
                Exit Sub
            ElseIf chk1 <> inbyte_m3(5) Then
                Exit Sub
            End If
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            ReDim InByte(1)
            For i = 0 To 1
                InByte(i) = (CByte(inbyte_m3((i * 2) + 1) And &HF) * 16) + CByte(inbyte_m3(i * 2) And &HF)
            Next i
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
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
            ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
            pusablb0.Text = stdshow(30)
            pusablb1.Text = stdshow(31)
            pusablb2.Text = stdshow(32)
            pusablb3.Text = stdshow(33)
            pusablb4.Text = stdshow(34)
        End If
        '333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333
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
        pulse_cnt1 = pulse_cnt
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
        pulse_cnt1 = pulse_cnt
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
        pulse_cnt1 = pulse_cnt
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
        pulse_cnt1 = pulse_cnt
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
        pulse_cnt1 = pulse_cnt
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
        pulse_cnt1 = pulse_cnt
        std_f = True
    End Sub

    Private Sub pusonbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusonbutt.Click
        pulse_mod = 0
        pulse_cnt = pulse_cnt1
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

    Private Sub Timer3_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer3.Tick
        wabut_f = True
    End Sub
End Class
