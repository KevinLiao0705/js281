Public Class Form1

    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles exitbutt.Click
        End
    End Sub

    Private Sub cacubutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt.Click
        Dim high, low As Integer

        high = k1tb.Text * 4.6 + k2tb.Text * 14.8 + k3tb.Text * 27.6 + k4tb.Text * 258
        low = k1tb.Text * 455.4 + k2tb.Text * 725.2 + k3tb.Text * 892.4 + k4tb.Text * 6192
        resulttb.Text = (high / (high + low)) * 100
    End Sub
End Class
