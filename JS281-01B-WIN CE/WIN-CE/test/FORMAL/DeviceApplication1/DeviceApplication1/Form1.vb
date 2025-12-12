Public Class Form1



    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Timer1.Interval = 100
        Timer1.Enabled = True
    End Sub

    Private Sub downbtn_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles downbtn.Click
        If data_cnt = 4 Then
            upbtn.Visible = True
            downbtn.Visible = False
        Else
            data_cnt = data_cnt + 1
            upbtn.Visible = True
        End If
    End Sub

    Private Sub upbtn_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles upbtn.Click
        If data_cnt = 0 Then
            upbtn.Visible = False
            downbtn.Visible = True
        Else
            data_cnt = data_cnt - 1
            downbtn.Visible = True
        End If
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim i As Integer
        i = data_cnt
        Label1.Text = textdata(i)
        Label2.Text = updata(i)
        Label3.Text = downdata(i)
    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button1.Click
        Dim f1 As Form2
        f1 = New Form2()
        f1.ShowDialog()
    End Sub
End Class
