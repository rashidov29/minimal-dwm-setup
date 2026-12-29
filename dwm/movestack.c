static void
movestack(const Arg *arg)
{
	Client *c = NULL, *p = NULL, *pc = NULL, *i;

	if (!selmon->sel || selmon->sel->isfloating || (selmon->sel->isfullscreen && lockfullscreen))
		return;

	if (arg->i > 0) {
		/* find the client after selmon->sel */
		for (c = selmon->sel->next; c && (!ISVISIBLE(c) || c->isfloating); c = c->next);
		if (!c)
			for (c = selmon->clients; c && (!ISVISIBLE(c) || c->isfloating); c = c->next);
	} else {
		/* find the client before selmon->sel */
		for (i = selmon->clients; i && i != selmon->sel; i = i->next)
			if (ISVISIBLE(i) && !i->isfloating)
				c = i;
		if (!c)
			for (; i; i = i->next)
				if (ISVISIBLE(i) && !i->isfloating)
					c = i;
	}
	/* find the client before selmon->sel and c */
	for (i = selmon->clients; i && (!p || !pc); i = i->next) {
		if (i->next == selmon->sel)
			p = i;
		if (i->next == c)
			pc = i;
	}

	/* swap c and selmon->sel in the selmon->clients list */
	if (c && c != selmon->sel) {
		Client *temp = selmon->sel->next == c ? selmon->sel : selmon->sel->next;
		selmon->sel->next = c->next == selmon->sel ? c : c->next;
		c->next = temp;

		if (p && p != c)
			p->next = c;
		if (pc && pc != selmon->sel)
			pc->next = selmon->sel;

		if (selmon->sel == selmon->clients)
			selmon->clients = c;
		else if (c == selmon->clients)
			selmon->clients = selmon->sel;

		arrange(selmon);
	}
}

static void
movemaster(const Arg *arg)
{
	Client *c = selmon->sel, *t, *lastmaster = NULL;
	int n = 0, idx = -1, target;

	if (!c || !selmon->lt[selmon->sellt]->arrange || c->isfloating
	    || (c->isfullscreen && lockfullscreen) || selmon->nmaster <= 0)
		return;

	for (t = nexttiled(selmon->clients); t; t = nexttiled(t->next)) {
		if (t == c)
			idx = n;
		n++;
	}
	if (idx < 0 || n <= selmon->nmaster)
		return;

	if (arg->i < 0) {
		/* move from stack to master (head of tiled list) */
		if (idx < selmon->nmaster)
			return;
		detach(c);
		attach(c);
	} else {
		/* move from master to stack (first slot after master) */
		if (idx >= selmon->nmaster)
			return;
		detach(c);
		target = selmon->nmaster;
		for (t = nexttiled(selmon->clients); t && target > 0; t = nexttiled(t->next)) {
			lastmaster = t;
			target--;
		}
		if (lastmaster) {
			c->next = lastmaster->next;
			lastmaster->next = c;
		} else {
			attach(c);
		}
	}

	focus(c);
	arrange(selmon);
}
