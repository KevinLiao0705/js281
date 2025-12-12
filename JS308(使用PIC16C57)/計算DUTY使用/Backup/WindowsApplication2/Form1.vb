Public Class Form1

    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles exitbutt.Click
        End
    End Sub

    Private Sub cacubutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt.Click
        Dim high, low As Integer

        high = k1tb.Text * 1.8 + k2tb.Text * 4 + k3tb.Text * 32
        low = k1tb.Text * 178.2 + k2tb.Text * 196 + k3tb.Text * 768

        resulttb.Text = (high / (high + low)) * 100
    End Sub
End Class
