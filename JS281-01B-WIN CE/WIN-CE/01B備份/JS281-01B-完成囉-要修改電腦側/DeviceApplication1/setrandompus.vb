Public Class setrandompus

    Private Sub setrandompus_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Me.TopMost = True
        Timer1.Interval = 100
        Timer1.Enabled = True
        If srpnud0.Value = 0 Then
            srpnud1.Visible = False
            srpnud2.Visible = False
            srpnud3.Visible = False
            srpnud4.Visible = False
            srpnud5.Visible = False
            srdlb1.Visible = False
            srdlb2.Visible = False
            srdlb3.Visible = False
            srdlb4.Visible = False
            srdlb5.Visible = False
            srpnudtimes1.Visible = False
            srpnudtimes2.Visible = False
            srpnudtimes3.Visible = False
            srpnudtimes4.Visible = False
            srpnudtimes5.Visible = False
            Panel2.Visible = False
            Panel3.Visible = False
        End If

        srpnud0.Value = randompusyes(1)
        srpnudtimes0.Value = randompusyes(2)
        srpnud1.Value = randompusyes(3)
        srpnudtimes1.Value = randompusyes(4)
        srpnud2.Value = randompusyes(5)
        srpnudtimes2.Value = randompusyes(6)
        srpnud3.Value = randompusyes(7)
        srpnudtimes3.Value = randompusyes(8)
        srpnud4.Value = randompusyes(9)
        srpnudtimes4.Value = randompusyes(10)
        srpnud5.Value = randompusyes(11)
        srpnudtimes5.Value = randompusyes(12)
        srpnud6.Value = randompusyes(13)
        srpnudtimes6.Value = randompusyes(14)
        srpnud7.Value = randompusyes(15)
        srpnudtimes7.Value = randompusyes(16)
        srpnud8.Value = randompusyes(17)
        srpnudtimes8.Value = randompusyes(18)
        srpnud9.Value = randompusyes(19)
        srpnudtimes9.Value = randompusyes(20)
        srpnud10.Value = randompusyes(21)
        srpnudtimes10.Value = randompusyes(22)
        srpnud11.Value = randompusyes(23)
        srpnudtimes11.Value = randompusyes(24)
        srpnud12.Value = randompusyes(25)
        srpnudtimes12.Value = randompusyes(26)
        srpnud13.Value = randompusyes(27)
        srpnudtimes13.Value = randompusyes(28)
        srpnud14.Value = randompusyes(29)
        srpnudtimes14.Value = randompusyes(30)
        srpnud15.Value = randompusyes(31)
        srpnudtimes15.Value = randompusyes(32)
        srpnud16.Value = randompusyes(33)
        srpnudtimes16.Value = randompusyes(34)
        srpnud17.Value = randompusyes(35)
        srpnudtimes17.Value = randompusyes(36)
    End Sub

    Private Sub srpbuttyes_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpbuttyes.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub srpbuttexit_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpbuttexit.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        If srpnud0.Value = 0 Then
            srpnud1.Visible = False
            srpnud2.Visible = False
            srpnud3.Visible = False
            srpnud4.Visible = False
            srpnud5.Visible = False
            srdlb1.Visible = False
            srdlb2.Visible = False
            srdlb3.Visible = False
            srdlb4.Visible = False
            srdlb5.Visible = False
            srpnudtimes1.Visible = False
            srpnudtimes2.Visible = False
            srpnudtimes3.Visible = False
            srpnudtimes4.Visible = False
            srpnudtimes5.Visible = False
            Panel2.Visible = False
            Panel3.Visible = False
        Else
            srpnud1.Visible = True
            srpnud2.Visible = True
            srpnud3.Visible = True
            srpnud4.Visible = True
            srpnud5.Visible = True
            srdlb1.Visible = True
            srdlb2.Visible = True
            srdlb3.Visible = True
            srdlb4.Visible = True
            srdlb5.Visible = True
            srpnudtimes1.Visible = True
            srpnudtimes2.Visible = True
            srpnudtimes3.Visible = True
            srpnudtimes4.Visible = True
            srpnudtimes5.Visible = True
        End If
        If srpnud5.Value = 0 Then
            Panel2.Visible = False
            Panel3.Visible = False
        Else
            Panel2.Visible = True
        End If
        If srpnud11.Value = 0 Then
            Panel3.Visible = False
        Else
            Panel3.Visible = True
        End If
    End Sub

    Private Sub srpnud0_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud0.ValueChanged
        randompus(1) = srpnud0.Value
    End Sub

    Private Sub srpnudtimes0_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes0.ValueChanged
        randompus(2) = srpnudtimes0.Value
    End Sub

    Private Sub srpnud1_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud1.ValueChanged
        randompus(3) = srpnud1.Value
    End Sub

    Private Sub srpnudtimes1_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes1.ValueChanged
        randompus(4) = srpnudtimes1.Value
    End Sub

    Private Sub srpnud2_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud2.ValueChanged
        randompus(5) = srpnud2.Value
    End Sub

    Private Sub srpnudtimes2_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes2.ValueChanged
        randompus(6) = srpnudtimes2.Value
    End Sub

    Private Sub srpnud3_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud3.ValueChanged
        randompus(7) = srpnud3.Value
    End Sub

    Private Sub srpnudtimes3_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes3.ValueChanged
        randompus(8) = srpnudtimes3.Value
    End Sub

    Private Sub srpnud4_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud4.ValueChanged
        randompus(9) = srpnud4.Value
    End Sub

    Private Sub srpnudtimes4_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes4.ValueChanged
        randompus(10) = srpnudtimes4.Value
    End Sub

    Private Sub srpnud5_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud5.ValueChanged
        randompus(11) = srpnud5.Value
    End Sub

    Private Sub srpnudtimes5_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes5.ValueChanged
        randompus(12) = srpnudtimes5.Value
    End Sub

    Private Sub srpnud6_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud6.ValueChanged
        randompus(13) = srpnud6.Value
    End Sub

    Private Sub srpnudtimes6_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes6.ValueChanged
        randompus(14) = srpnudtimes6.Value
    End Sub

    Private Sub srpnud7_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud7.ValueChanged
        randompus(15) = srpnud7.Value
    End Sub

    Private Sub srpnudtimes7_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes7.ValueChanged
        randompus(16) = srpnudtimes7.Value
    End Sub

    Private Sub srpnud8_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud8.ValueChanged
        randompus(17) = srpnud8.Value
    End Sub

    Private Sub srpnudtimes8_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes8.ValueChanged
        randompus(18) = srpnudtimes8.Value
    End Sub

    Private Sub srpnud9_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud9.ValueChanged
        randompus(19) = srpnud9.Value
    End Sub

    Private Sub srpnudtimes9_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes9.ValueChanged
        randompus(20) = srpnudtimes9.Value
    End Sub

    Private Sub srpnud10_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud10.ValueChanged
        randompus(21) = srpnud10.Value
    End Sub

    Private Sub srpnudtimes10_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes10.ValueChanged
        randompus(22) = srpnudtimes10.Value
    End Sub

    Private Sub srpnud11_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud11.ValueChanged
        randompus(23) = srpnud11.Value
    End Sub

    Private Sub srpnudtimes11_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes11.ValueChanged
        randompus(24) = srpnudtimes11.Value
    End Sub

    Private Sub srpnud12_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud12.ValueChanged
        randompus(25) = srpnud12.Value
    End Sub

    Private Sub srpnudtimes12_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes12.ValueChanged
        randompus(26) = srpnudtimes12.Value
    End Sub

    Private Sub srpnud13_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud13.ValueChanged
        randompus(27) = srpnud13.Value
    End Sub

    Private Sub srpnudtimes13_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes13.ValueChanged
        randompus(28) = srpnudtimes13.Value
    End Sub

    Private Sub srpnud14_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud14.ValueChanged
        randompus(29) = srpnud14.Value
    End Sub

    Private Sub srpnudtimes14_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes14.ValueChanged
        randompus(30) = srpnudtimes14.Value
    End Sub

    Private Sub srpnud15_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud15.ValueChanged
        randompus(31) = srpnud15.Value
    End Sub

    Private Sub srpnudtimes15_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes15.ValueChanged
        randompus(32) = srpnudtimes15.Value
    End Sub

    Private Sub srpnud16_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud16.ValueChanged
        randompus(33) = srpnud16.Value
    End Sub

    Private Sub srpnudtimes16_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes16.ValueChanged
        randompus(34) = srpnudtimes16.Value
    End Sub

    Private Sub srpnud17_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnud17.ValueChanged
        randompus(35) = srpnud17.Value
    End Sub

    Private Sub srpnudtimes17_ValueChanged(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpnudtimes17.ValueChanged
        randompus(36) = srpnudtimes17.Value
    End Sub
End Class