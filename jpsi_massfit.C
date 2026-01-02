void jpsi_massfit() {

	TFile *file = TFile::Open("../data.root");
  	TDirectory *dir = (TDirectory*)file->Get("TupleDSTBu2JpsiK1");
  	TTree *tree = (TTree*)dir->Get("MyTuple");

	TH1F *h1 = new TH1F(
		"h1",
		"Mass distribution of J/#psi ; M(J/#psi) [MeV/c^{2}]; Entries",
		50, 3060, 3130	
	);

	h1->SetLineColor(kBlack);
	h1->SetMarkerStyle(20);
	h1->SetMarkerSize(0.7);
	h1->SetStats(0);

	tree->Draw("Jpsi_M>>h1");

	TF1 *fit_func = new TF1(
		"fit_func",
		"[0]*exp(-0.5*((x-[1])/[2])^2)",
		3056, 3140
	);

	fit_func->SetParameters(25000, 3096, 15);
	fit_func->SetParLimits(1,3050,3100);
	
	fit_func->SetLineColor(kRed);
	fit_func->SetLineWidth(3);

	h1->Fit("fit_func","R");

	TF1 *f_sig = new TF1(
		"f_sig",
		"[0]*exp(-0.5*((x-[1])/[2])^2)",
		3056, 3140 
	);

	f_sig->SetParameters(
		fit_func->GetParameter(0),
		fit_func->GetParameter(1),
		fit_func->GetParameter(2)
	);

	f_sig->SetLineColor(kBlue+1);
	f_sig->SetLineWidth(3);
	f_sig->SetLineStyle(2);
	f_sig->Draw("same");

	TLegend *leg = new TLegend(0.12, 0.65, 0.45, 0.88);
	leg->SetBorderSize(0);
	leg->SetFillStyle(0);
	leg->SetTextSize(0.035);

	leg->AddEntry(h1, "Data", "lep");
  	leg->AddEntry(fit_func, "Total fit", "l");
  	leg->AddEntry(f_sig, "Signal (Gaussian)", "l");

  	leg->Draw();

  	TLatex latex;
  	latex.SetNDC();
  	latex.SetTextSize(0.035);

  	latex.DrawLatex(0.59, 0.83,
    		Form("M_{J/#psi} = %.1f #pm %.1f MeV/c^{2}",
      		fit_func->GetParameter(1),
      		fit_func->GetParError(1))
  	);

	latex.DrawLatex(0.64, 0.77,
    		Form("#sigma = %.1f #pm %.1f MeV/c^{2}",
      		fit_func->GetParameter(2),
      		fit_func->GetParError(2))
  	);
}
