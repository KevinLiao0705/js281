Imports System.IO.Ports
Imports System.Text

Public Class formmain
    Dim RS232 As SerialPort

    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        txtout_f = False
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
        mParity = Parity.Odd  '同位位元檢查設定
        mDataBit = 8    '資料位元設定值
        mStopbit = StopBits.One  '停止位元設定值
        '建立一個通訊埠物件
        RS232 = New IO.Ports.SerialPort(mPortName, mBaudRate, mParity, mDataBit, mStopbit)
        If Not RS232.IsOpen Then  '尚未開啟
            RS232.Open()  '開啟通訊埠
            Timer1.Interval = 100
            Timer1.Enabled = True
            Timer2.Interval = 100
            Timer2.Enabled = True
        End If

    End Sub

    Private Sub btnsend_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles btnsend.Click
        Dim chksumout, i, chksumddout As Integer
        Dim chkout0, chkout1 As Byte
        Dim chkoutdd0, chkoutdd1 As Byte
        Dim dataout() As Byte = {"64", "197", "32", "48", "64", "1", "3", "8", "4", chkout0, chkout1}
        Dim ddout() As Byte = {"80", txtout0.Text, txtout1.Text, txtout2.Text, txtout3.Text, txtout4.Text, txtout5.Text, txtout6.Text, txtout7.Text, chkoutdd0, chkoutdd1}


        For i = 1 To 8 Step 1
            chksumout = chksumout + dataout(i)
        Next i
        dataout(9) = CByte((chksumout Mod 256) And &HFF)
        dataout(10) = CByte(((chksumout \ 256) Mod 256) And &HFF)
        For i = 1 To 8 Step 1
            chksumddout = chksumddout + ddout(i)
        Next i
        ddout(9) = CByte((chksumddout Mod 256) And &HFF)
        ddout(10) = CByte((chksumddout \ 256) And &HFF)
        txti1.Text = ddout(9)
        txti2.Text = ddout(10)
        Try
            RS232.Write(dataout, 0, 11)
            RS232.Write(ddout, 0, 11)
        Catch ex As Exception

        End Try

    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim InByte(10) As Byte, ReadCount, chacksum, i, chk0, chk1 As Integer
        If RS232.BytesToRead <= 0 Then Exit Sub

        '呼叫Read方法
        ReadCount = RS232.Read(InByte, 0, 11)
        If ReadCount = 0 Then  '若無資料則跳出
            Exit Sub
        Else
            For i = 1 To 8 Step 1
                chacksum = chacksum + InByte(i)
            Next i
            chk0 = chacksum Mod 256
            chk1 = (chacksum / 256) Mod 256

            If chk0 <> InByte(9) Then
                Exit Sub
            ElseIf chk1 <> InByte(10) Then
                Exit Sub
            End If

            If InByte(0) = 16 Then
                For Each bData As Byte In InByte
                    '若有資料則加到接收的文字框
                    txti1.Text = InByte(1)
                    txti2.Text = InByte(2)
                    txti3.Text = InByte(3)
                    txti4.Text = InByte(4)
                    txti5.Text = InByte(5)
                    txti6.Text = InByte(6)
                    txti7.Text = InByte(7)
                    txti8.Text = InByte(8)
                Next
            ElseIf InByte(0) = 24 Then
                For Each bData As Byte In InByte
                    txtii1.Text = InByte(1)
                    txtii2.Text = InByte(2)
                    txtii3.Text = InByte(3)
                    txtii4.Text = InByte(4)
                    txtii5.Text = InByte(5)
                    txtii6.Text = InByte(6)
                    txtii7.Text = InByte(7)
                    txtii8.Text = InByte(8)
                Next
            End If
        End If
    End Sub

    Private Sub butout0_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout0.Click
        With rige
            .cacu = txtout0.Text
        End With
        ss = 0
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub Timer2_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer2.Tick
        If txtout_f = True Then
            With rige
                txtout0.Text = txto(0)
                txtout1.Text = txto(1)
                txtout2.Text = txto(2)
                txtout3.Text = txto(3)
                txtout4.Text = txto(4)
                txtout5.Text = txto(5)
                txtout6.Text = txto(6)
                txtout7.Text = txto(7)
            End With
        End If
    End Sub

    Private Sub butout1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout1.Click
        With rige
            .cacu = txtout1.Text
        End With
        ss = 1
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout2.Click
        With rige
            .cacu = txtout2.Text
        End With
        ss = 2
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout3.Click
        With rige
            .cacu = txtout3.Text
        End With
        ss = 3
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout4.Click
        With rige
            .cacu = txtout4.Text
        End With
        ss = 4
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout5.Click
        With rige
            .cacu = txtout5.Text
        End With
        ss = 5
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout6.Click
        With rige
            .cacu = txtout6.Text
        End With
        ss = 6
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub

    Private Sub butout7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butout7.Click
        With rige
            .cacu = txtout7.Text
        End With
        ss = 7
        Dim f1 As caculator
        f1 = New caculator()
        f1.Show()
    End Sub
End Class
