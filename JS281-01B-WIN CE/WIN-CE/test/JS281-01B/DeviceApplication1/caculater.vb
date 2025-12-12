Public Class caculater

    Private Sub caculater_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Me.TopMost = True
        caculbback.ForeColor = Color.DodgerBlue
        caculbback.Text = caculbr
        caculbrange.Text = caculbll & " ~ " & caculblr
        caculbr1 = 0
    End Sub

    Private Sub cacubutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt1.Click
        caculbr1 = caculbr1 * 10 + 1
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt2.Click
        caculbr1 = caculbr1 * 10 + 2
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt3.Click
        caculbr1 = caculbr1 * 10 + 3
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt4.Click
        caculbr1 = caculbr1 * 10 + 4
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt5.Click
        caculbr1 = caculbr1 * 10 + 5
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt6.Click
        caculbr1 = caculbr1 * 10 + 6
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt7.Click
        caculbr1 = caculbr1 * 10 + 7
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt8.Click
        caculbr1 = caculbr1 * 10 + 8
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubuttclr_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttclr.Click
        caculbback.Text = 0
        caculbr1 = 0
    End Sub

    Private Sub cacubuttyes_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttyes.Click
        cacutest = caculbback.Text
        If cacutest >= caculbll And cacutest <= caculblr Then
            Me.TopMost = False
            Me.Close()
            caculbr = caculbback.Text
        Else
            caculbback.Text = caculbr
            caculbr1 = 0
            caculbback.ForeColor = Color.DodgerBlue
        End If
    End Sub

    Private Sub cacubutt9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt9.Click
        caculbr1 = caculbr1 * 10 + 9
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt10.Click
        caculbr1 = caculbr1 * 10 + 0
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

End Class