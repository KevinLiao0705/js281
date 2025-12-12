Public Class caculater

    Private Sub caculater_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Me.TopMost = True
        caculbback.Text = caculbr
        caculbrange.Text = caculbll & " ~ " & caculblr
    End Sub

    Private Sub cacubutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt1.Click
        caculbback.Text = caculbback.Text + 1000
    End Sub

    Private Sub cacubutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt2.Click
        caculbback.Text = caculbback.Text + 100
    End Sub

    Private Sub cacubutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt3.Click
        caculbback.Text = caculbback.Text + 10
    End Sub

    Private Sub cacubutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt4.Click
        caculbback.Text = caculbback.Text + 1
    End Sub

    Private Sub cacubutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt5.Click
        caculbback.Text = caculbback.Text - 1000
    End Sub

    Private Sub cacubutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt6.Click
        caculbback.Text = caculbback.Text - 100
    End Sub

    Private Sub cacubutt7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt7.Click
        caculbback.Text = caculbback.Text - 10
    End Sub

    Private Sub cacubutt8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt8.Click
        caculbback.Text = caculbback.Text - 1
    End Sub

    Private Sub cacubuttclr_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttclr.Click
        caculbback.Text = 0
    End Sub

    Private Sub cacubuttyes_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttyes.Click
        cacutest = caculbback.Text
        If cacutest >= caculbll And cacutest <= caculblr Then
            Me.TopMost = False
            Me.Close()
            caculbr = caculbback.Text
        Else
            caculbback.Text = 0
        End If
    End Sub

    Private Sub cacubuttexit_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttexit.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub cacubutt9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt9.Click
        caculbback.Text = caculbback.Text + 10000
    End Sub

    Private Sub cacubutt10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt10.Click
        caculbback.Text = caculbback.Text - 10000
    End Sub

End Class