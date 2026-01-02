void k_massfit(){

	TFile *file = TFile::Open("../data.root");
  	TDirectory *dir = (TDirectory*)file->Get("TupleDSTBu2JpsiK1");
  	TTree *tree = (TTree*)dir->Get("MyTuple");

	TH1F *h1 = new TH1F(
		"h1",
		"K Meson Mass Distribution; ; M(K) [MeV/c^{2}]; Entries",
		30,493.677004095, 493.677004101 
	);

	h1->SetLineColor(kBlack);
	h1->SetMarkerStyle(20);
	h1->SetMarkerSize(0.7);
	h1->SetStats(0);

 	tree->Draw("K_M>>h1");

	TF1 *fit_func = new TF1(
		"fit_func",
		"[0]*exp(-0.5*((x-[1])/[2])^2)",
		493.6,
		493.9
	);

	fit_func->SetParameters(30000, 493.6770040978,0.0000000004);
	h1->Fit("fit_func","R");
}
