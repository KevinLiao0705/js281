Public Class caculator
    Private Sub butcacuexit_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butcacuexit.Click
        Me.TopMost = False
        Me.Hide()
        With rige
            txto(ss) = txtback.Text
        End With
        txtout_f = True
    End Sub

    Private Sub txtback_TextChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles txtback.TextChanged

    End Sub

    Private Sub butclear_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles butclear.Click
        txtback.Text = 0
    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button1.Click
        txtback.Text = txtback.Text + 1000
    End Sub

    Private Sub Button5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button5.Click
        txtback.Text = txtback.Text - 1000
    End Sub

    Private Sub Button2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button2.Click
        txtback.Text = txtback.Text + 100
    End Sub

    Private Sub Button6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button6.Click
        txtback.Text = txtback.Text - 100
    End Sub

    Private Sub Button3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button3.Click
        txtback.Text = txtback.Text + 10
    End Sub

    Private Sub Button7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button7.Click
        txtback.Text = txtback.Text - 10
    End Sub

    Private Sub Button4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button4.Click
        txtback.Text = txtback.Text + 1
    End Sub

    Private Sub Button8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button8.Click
        txtback.Text = txtback.Text - 1
    End Sub

    Private Sub caculator_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Me.TopMost = True
        With rige
            txtback.Text = .cacu
        End With
    End Sub
End Class